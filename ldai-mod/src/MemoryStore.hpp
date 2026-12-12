#pragma once
#include <Geode/Geode.hpp>
#include <matjson.hpp>
#include <fstream>

using namespace geode::prelude;

// Tek bir objenin kaydi: id, konum, rotasyon, olcek, renk kanali.
struct RecordedObject {
    int id;
    float x, y, rotation, scale;
    int colorChannel;
    int zLayer;
};

// Oynanan/acilan her levelden toplanan objeleri diske yazan basit "hafiza".
// Format: resources/.../ldai-memory/<levelID>.json icinde obje listesi,
// ayrica tum levellerden biriken id sayimlari icin memory_summary.json.
class MemoryStore {
public:
    static std::filesystem::path dir() {
        std::filesystem::path p(Mod::get()->getSaveDir().string());
        p /= "ldai-memory";
        std::filesystem::create_directories(p);
        return p;
    }

    static void save(int levelID, std::string const& levelName,
                      std::vector<RecordedObject> const& objs) {
        matjson::Value root = matjson::Value::object();
        root["levelID"] = levelID;
        root["levelName"] = levelName;
        root["objectCount"] = static_cast<int>(objs.size());

        matjson::Value arr = matjson::Value::array();
        for (auto const& o : objs) {
            matjson::Value jo = matjson::Value::object();
            jo["id"] = o.id;
            jo["x"] = o.x;
            jo["y"] = o.y;
            jo["rot"] = o.rotation;
            jo["scale"] = o.scale;
            jo["color"] = o.colorChannel;
            jo["z"] = o.zLayer;
            arr.push(jo);
        }
        root["objects"] = arr;

        auto file = dir() / (std::to_string(levelID) + ".json");
        std::ofstream out(file);
        out << root.dump(matjson::NO_INDENTATION);
        out.close();

        updateSummary(objs);
        log::info("ldAI: {} obje kaydedildi ({})", objs.size(), levelName);
    }

    // id -> kac kere gorulmus, basit frekans tablosu (generator'un
    // "en sik kullanilan objeler" onerisi icin).
    static void updateSummary(std::vector<RecordedObject> const& objs) {
        auto summaryPath = dir() / "memory_summary.json";
        matjson::Value summary = matjson::Value::object();
        if (std::filesystem::exists(summaryPath)) {
            std::ifstream in(summaryPath);
            std::string content((std::istreambuf_iterator<char>(in)),
                                 std::istreambuf_iterator<char>());
            if (auto parsed = matjson::parse(content)) {
                summary = *parsed;
            }
        }
        if (!summary.contains("counts")) {
            summary["counts"] = matjson::Value::object();
        }
        for (auto const& o : objs) {
            auto key = std::to_string(o.id);
            int cur = summary["counts"].contains(key)
                          ? summary["counts"][key].asInt().unwrapOr(0)
                          : 0;
            summary["counts"][key] = cur + 1;
        }
        std::ofstream out(summaryPath);
        out << summary.dump(matjson::NO_INDENTATION);
    }

    static int totalRecordedLevels() {
        int n = 0;
        if (std::filesystem::exists(dir())) {
            for (auto& entry : std::filesystem::directory_iterator(dir())) {
                if (entry.path().filename() != "memory_summary.json") n++;
            }
        }
        return n;
    }
};
