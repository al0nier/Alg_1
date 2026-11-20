#include "map_file.h"
#include "static_cube.h"
#include "target.h"
#include "camera_marker.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

bool MapFile::Save(const GameWorld& world) {
    std::ofstream file("level.map");
    if (!file.is_open()) return false;
    file << std::setprecision(9);
    const char* names[] = { "", "SmallCube", "LargeCube", "PlayerSpawn", "CameraSpawn" };

    for (GameObject* object : world.GetObjects()) {
        if (object->type == EnemyObject) continue;
        file << names[object->type] << " " << object->position.x << " "
            << object->position.y << " " << object->position.z << "\n";
    }
    file.close();
    return !file.fail();
}

bool MapFile::Load(GameWorld& world) {
    std::ifstream file("level.map");
    if (!file.is_open()) return false;

    struct Record {
        int type;
        Vector3 position;
    };
    std::vector<Record> records;
    std::string line;
    bool hasPlayer = false;
    bool hasCamera = false;

    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        Record record{};
        std::istringstream stream(line);
        std::string name, extra;
        if (!(stream >> name >> record.position.x >> record.position.y >> record.position.z))
            return false;
        if (stream >> extra) return false;

        if (name == "SmallCube")
            record.type = SmallCube;
        else if (name == "LargeCube") 
            record.type = LargeCube;
        else if (name == "PlayerSpawn") 
            record.type = PlayerSpawn;
        else if (name == "CameraSpawn") 
            record.type = CameraSpawn;
        else return false;

        if (!std::isfinite(record.position.x) || !std::isfinite(record.position.y) ||
            !std::isfinite(record.position.z)) return false;
        if (record.type == PlayerSpawn) {
            if (hasPlayer) return false;
            hasPlayer = true;
        }
        if (record.type == CameraSpawn) {
            if (hasCamera) return false;
            hasCamera = true;
        }
        records.push_back(record);
    }
    if (file.bad()) return false;

    world.Clear();
    for (const Record& record : records) {
        if (record.type == SmallCube)
            world.AddObject(new StaticCube(record.position));
        else if (record.type == LargeCube)
            world.AddObject(new StaticCube(record.position, true));
        else if (record.type == PlayerSpawn)
            world.AddObject(new Target(record.position));
        else if (record.type == CameraSpawn)
            world.AddObject(new CameraMarker(record.position));
    }
    return true;
}
