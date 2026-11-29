#include "Scene.h"
#include "../Render/Image.h"
#include <algorithm>

void Scene::Update(float dt) {
    isUpdating = true;  // この間のCreateObjectはpendingObjects行きにする

    for (auto& obj : objects)
        if (obj->GetIsActive()) obj->Update(dt);

    isUpdating = false;

    // Destroy()された(非アクティブなだけ、ではない)オブジェクトだけを実際に破棄する。
    // 破棄前にUninit()を呼び、テクスチャ解放やCollider登録解除などの後片付けをする
    for (auto& obj : objects)
        if (obj->GetIsDestroyed()) obj->Uninit();

    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [](const auto& obj) { return obj->GetIsDestroyed(); }),
        objects.end());

    // Update中に生成されたオブジェクトを、ここでまとめてobjectsへ移す
    for (auto& obj : pendingObjects)
        objects.push_back(std::move(obj));
    pendingObjects.clear();
}

namespace {
    // 半透明の部品の遠さ(大きいほど奥=先に描く)
    float GetSortDepth(const Component& component) {
        XMFLOAT3 position;
        if (!component.HasSortPosition(position))
            XMStoreFloat3(&position, component.GetOwner()->transform.GetWorldMatrix().r[3]);

        const XMFLOAT3& eye = Image::GetCamera3D().position;
        // 2Dは遠近が無いので奥行き(z)だけ。深度バッファに書く値と同じ「カメラのzからの差」にして、3Dの距離と比べられるようにする
        if (component.IsSortedAs2D()) return position.z - eye.z;
        return XMVectorGetX(XMVector3Length(XMLoadFloat3(&position) - XMLoadFloat3(&eye)));
    }
}

void Scene::Draw() {
    // パス1: UIモードのスプライト以外(3Dメッシュ・Worldスプライト・Text・ゲージなど)を、
    // drawPriorityが小さいもの(スカイボックスなど)から順に描画する。
    // 同じdrawPriority内では、先に不透明な部品を全部(z座標が小さいものから順に)描き、その後で半透明の部品を遠い順に描き、
    // 最後に2Dのデバッグ線(IsDrawnAfterTransparent)を描く。
    // UIモードのスプライトは、描かずにImageの「UIキュー」へ積んでおく(後のパス2で描く)。
    // objects自体の並び順(Update順や生成順)は変えたくないので、描画用の一時リストだけ作ってソートする
    struct DrawItem {
        GameObject* obj;
        int order;   // 作った順(objectsの中の位置)
    };
    std::vector<DrawItem> drawOrder;
    drawOrder.reserve(objects.size());
    for (size_t i = 0; i < objects.size(); i++)
        if (objects[i]->GetIsActive()) drawOrder.push_back({ objects[i].get(), (int)i });

    // 同じ並びのものは作った順のまま(stable_sort)
    std::stable_sort(drawOrder.begin(), drawOrder.end(),
        [](const DrawItem& a, const DrawItem& b) {
            if (a.obj->GetDrawPriority() != b.obj->GetDrawPriority())
                return a.obj->GetDrawPriority() < b.obj->GetDrawPriority();
            return a.obj->transform.position.z < b.obj->transform.position.z;
        });

    struct LaterItem {
        Component* component;
        float depth;   // 遠さ(半透明の並べ替え用)
        int order;     // 作った順
    };
    std::vector<LaterItem> transparentOrder;    // 半透明の部品
    std::vector<LaterItem> lastOrder;           // 半透明より後に描く部品
    std::vector<Component*> transparents;       // 今のオブジェクトの半透明の部品
    std::vector<Component*> afterTransparents;  // 今のオブジェクトの、半透明より後に描く部品

    Image::BeginUiQueue();
    for (size_t i = 0; i < drawOrder.size(); ) {
        const int priority = drawOrder[i].obj->GetDrawPriority();
        transparentOrder.clear();
        lastOrder.clear();

        // 不透明: 同じdrawPriorityの物を全部描きながら、後で描く部品を集める
        for (; i < drawOrder.size() && drawOrder[i].obj->GetDrawPriority() == priority; i++) {
            const DrawItem& item = drawOrder[i];
            Image::SetDrawOrder(priority, item.order);   // UIモードの描画を積む時の並び(drawPriority → 作った順)
            transparents.clear();
            afterTransparents.clear();
            item.obj->DrawOpaque(transparents, afterTransparents);
            for (Component* component : transparents)
                transparentOrder.push_back({ component, GetSortDepth(*component), item.order });
            for (Component* component : afterTransparents)
                lastOrder.push_back({ component, 0.f, item.order });
        }

        // 後で描く部品を1つ描く(集めた後に、非アクティブ・無効にされた物は描かない)
        auto drawLater = [priority](const LaterItem& item) {
            if (!item.component->GetOwner()->GetIsActive() || !item.component->IsEnabled()) return;
            Image::SetDrawOrder(priority, item.order);
            item.component->Draw();
        };

        // 半透明: 遠い物から順に描く(同じ遠さは、集めた順のまま)
        std::stable_sort(transparentOrder.begin(), transparentOrder.end(),
            [](const LaterItem& a, const LaterItem& b) { return a.depth > b.depth; });
        for (const LaterItem& item : transparentOrder) drawLater(item);

        // 最後: 2Dのデバッグ線など(画像の上に重ねる。集めた順のまま)
        for (const LaterItem& item : lastOrder) drawLater(item);
    }

    // パス2: 積んだUIモードのスプライトを、drawPriority → 作った順(zは使わない)に、深度を使わず最前面に描く
    Image::FlushUiQueue();

    // パス3: Direct2Dで描く文字・四角(Text::Draw・Image::DrawRect)を、UIスプライトの後に、呼んだ順に描く
    Image::FlushOverlayQueue();
}

void Scene::Uninit() {
    for (auto& obj : objects)
        obj->Uninit();
    objects.clear();

    // 通常はUpdate末尾で空になるはずだが、念のため
    for (auto& obj : pendingObjects)
        obj->Uninit();
    pendingObjects.clear();
}
