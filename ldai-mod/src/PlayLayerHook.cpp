#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include "MemoryStore.hpp"

using namespace geode::prelude;

// PlayLayer acildiginda levelin objelerini okuyup MemoryStore'a yazar.
// NOT: GameObject'in renk kanali alani GD/Geode surumune gore degisebilir;
// burada 0 birakildi, gerekirse GameObject.hpp'deki guncel alana gore
// (m_baseColor / getBaseColor() gibi) doldurulmali.
class $modify(LDAIPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (!dontCreateObjects && m_objects) {
            std::vector<RecordedObject> recorded;
            recorded.reserve(m_objects->count());

            CCObject* obj;
            CCARRAY_FOREACH(m_objects, obj) {
                auto* go = static_cast<GameObject*>(obj);
                if (!go) continue;
                RecordedObject r{};
                r.id = go->m_objectID;
                r.x = go->getPositionX();
                r.y = go->getPositionY();
                r.rotation = go->getRotation();
                r.scale = go->getScale();
                r.colorChannel = 0;
                r.zLayer = go->getZOrder();
                recorded.push_back(r);
            }

            auto name = level ? std::string(level->m_levelName) : std::string("unknown");
            auto id = level ? level->m_levelID.value() : 0;
            MemoryStore::save(id, name, recorded);
        }

        return true;
    }
};
