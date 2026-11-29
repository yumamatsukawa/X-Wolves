#pragma once
#include <DirectXMath.h>
#include "../Physics/Collider.h"

class GameObject;

// すべてのComponentの基底クラス。
// UnityでいうMonoBehaviourに近い役割で、GameObjectに後から付け外しして使う。
class Component {
private:
    GameObject* owner = nullptr;
    bool enabled = true;

public:
    virtual ~Component() {};

    // GameObject::AddComponentで追加された直後に1回だけ呼ばれる
    virtual void Init() {}
    // 毎フレーム呼ばれる(ロジック更新)
    virtual void Update(float dt) {}
    // 毎フレーム呼ばれる(描画)
    virtual void Draw() {}
    // GameObjectが破棄される時に呼ばれる
    virtual void Uninit() {}
    // GameObject::SetActive()が呼ばれた時に通知される(ObjectPoolでの使い回し検知などに使う)
    virtual void OnActiveChanged(bool active) {}

    // ─── 描く順番(Scene::Draw が使う) ──────────
    // 半透明の物を描く部品は true を返す。同じ drawPriority の不透明な物を全部描いた後に、遠い物から順に Draw が呼ばれる。
    // 自分で作った部品が Mesh::Draw / Image::Draw で半透明の物を描く時は、override して true を返す
    virtual bool IsTransparent() const { return false; }
    // 遠さを測る位置(ワールド座標)がオーナーの位置と違う時は、position に入れて true を返す
    virtual bool HasSortPosition(DirectX::XMFLOAT3& position) const { return false; }
    // 2D(遠近なし)で描く部品は true。カメラからの距離ではなく、z(大きいほど奥)で比べる
    virtual bool IsSortedAs2D() const { return false; }
    // 同じ drawPriority の半透明の物より後に描く部品は true(深度を使わない2Dのデバッグ線を、画像の上に重ねるため)
    virtual bool IsDrawnAfterTransparent() const { return false; }

    // ─── 当たり判定のコールバック ───────────────
    // 付いているGameObjectが誰かと当たった時、その全Componentに通知される。
    // 反応したいComponent(例: MapController)だけがoverrideすればよい。

    // すり抜ける当たり判定
    virtual void OnTriggerEnter(Collider2D* other) {}    // あたった瞬間
    virtual void OnTriggerStay(Collider2D* other) {}     // あたっている間
    virtual void OnTriggerExit(Collider2D* other) {}     // 離れた瞬間

    // すり抜けない当たり判定
    virtual void OnCollisionEnter(CollisionInfo info) {} // あたった瞬間
    virtual void OnCollisionStay(CollisionInfo info) {}  // あたっている間
    virtual void OnCollisionExit(CollisionInfo info) {}  // 離れた瞬間

    void SetOwner(GameObject* go) { owner = go; }  // GameObjectを設定
    GameObject* GetOwner() const { return owner; } // GameObjectを返す

    bool IsEnabled() const { return enabled; }
    void SetEnabled(bool v) { enabled = v; }
};
