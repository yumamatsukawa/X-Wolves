#include "Map.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include "../Engine/Physics/RigidbodyComponent.h"

//吉居蒼一郎 2026/12/03


GameObject* CreateGround(Scene& scene) {
    // タグを"Ground"にしておくと、VisionComponentの視線がさえぎられる(付け忘れると素通しになる)
    GameObject* Ground = scene.CreateObject("Ground", "Ground");
    Ground->transform.position = { 0.0f, -0.05f, 0.0f };
    Ground->transform.scale = { 120.0f, 0.1f, 80.0f };//上40 横60

    // 見た目(画像を引き伸ばして、灰色にする)
    auto* sprite = Ground->AddComponent<MeshRenderer>(Mesh::CreateCube());

    Ground->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return Ground;
}

// 家
GameObject* CreateHouse(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Cube", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 5.0f, 8.0f, 10.0f };

    obj->AddComponent<MeshRenderer>(Mesh::CreateCube());

    obj->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

//発電所
GameObject* CreateStation(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Cube", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 12.0f, 8.0f, 10.0f };

    obj->AddComponent<MeshRenderer>(Mesh::CreateCube());

    obj->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

//墓場
GameObject* CreateGraveyard(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Cube", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 12.0f, 8.0f, 12.0f };

    obj->AddComponent<MeshRenderer>(Mesh::CreateCube());

    obj->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

//協会
GameObject* CreateAssociation(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Cube", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 17.0f, 8.0f, 5.0f };

    obj->AddComponent<MeshRenderer>(Mesh::CreateCube());

    obj->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

//館
GameObject* CreateMansson(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Cube", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 13.0f, 8.0f, 10.0f };

    obj->AddComponent<MeshRenderer>(Mesh::CreateCube());

    obj->AddComponent<BoxRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

// 円形の床
GameObject* CreateCircle(Scene& scene, DirectX::XMFLOAT3 position)
{
    GameObject* obj = scene.CreateObject("Circle", "Wall");

    obj->transform.position = position;
    obj->transform.scale = { 8.0f, 8.0f, 8.0f };

	obj->AddComponent<MeshRenderer>(Mesh::CreateSphere());

    obj->AddComponent<SphereRigidbodyComponent>(BodyType::Static);   // 動かない物体にする

    return obj;
}

// 物体をまとめて作る
void CreateObjects(Scene& scene)
{
    // 家(下)
    CreateHouse(scene, { 30.0f, -0.1f, -30.0f });
    CreateHouse(scene, { 20.0f, -0.1f, -30.0f });
    CreateHouse(scene, { 10.0f, -0.1f, -30.0f });
    CreateHouse(scene, { 0.0f, -0.1f, -30.0f });
    CreateHouse(scene, { -10.0f, -0.1f, -30.0f });
    CreateHouse(scene, { -20.0f, -0.1f, -30.0f });
    CreateHouse(scene, { -30.0f, -0.1f, -30.0f });
	// 家(上)
	CreateHouse(scene, { 48.0f, -0.1f, 30.0f });
	CreateHouse(scene, { 38.0f, -0.1f, 30.0f });
	CreateHouse(scene, { 28.0f, -0.1f, 30.0f });
	CreateHouse(scene, { 18.0f, -0.1f, 30.0f });
	CreateHouse(scene, { 8.0f, -0.1f, 30.0f });
	CreateHouse(scene, { -2.0f, -0.1f, 30.0f });
	CreateHouse(scene, { -12.0f, -0.1f, 30.0f });
	//家(右)
    CreateHouse(scene, { 55.0f, -0.1f, 18.0f });
    CreateHouse(scene, { 55.0f, -0.1f, 6.0f });
    CreateHouse(scene, { 55.0f, -0.1f, -6.0f });
    CreateHouse(scene, { 55.0f, -0.1f, -18.0f });
	//家(左)
	CreateHouse(scene, { -43.0f, -0.1f, 6.0f });
    CreateHouse(scene, { -43.0f, -0.1f, -6.0f });
    CreateHouse(scene, { -43.0f, -0.1f, -18.0f });
	//墓場
    CreateGraveyard(scene, { -43.0f, -0.1f, 20.0f });
    //発電所
    CreateStation(scene, { -45.0f, -0.1f, -30.0f });
	//協会
	CreateAssociation(scene, { -35.0f, -0.1f, 34.0f });
	//館
	CreateMansson(scene, { 45.0f, -0.1f, -33.0f });
    //床
	CreateCircle(scene, { 0.0f, -2.0f, 0.0f });
}