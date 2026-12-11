#include "map_file.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

bool MapFile::Save(const GameWorld& world, const char* path) {
    std::ofstream file(path);
    if (!file.is_open()) return false;
    file << std::setprecision(9);
    const char* names[] = { "", "SmallCube", "LargeCube", "PlayerSpawn", "CameraSpawn", "",
        "BowlingBall", "BowlingPin", "Fountain", "SparkWire" };

    for (GameObject* object : world.GetObjects()) {
        if (object->type == EnemyObject) continue;
        file << names[object->type] << " " << object->position.x << " "
            << object->position.y << " " << object->position.z;
        if (object->type == BowlingBall) file << " " << object->size.x;
        file << "\n";
    }
    file.close();
    return !file.fail();
}

bool MapFile::Load(GameWorld& world, const char* path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    struct Record {
        ObjectType type;
        float diameter = 1;
        Vector3 position;
    };
    std::vector<Record> records;
    std::string line;
    bool hasPlayer = false;
    bool hasCamera = false;
    bool hasBall = false;

    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        Record record{};
        std::istringstream stream(line);
        std::string name, extra;
        if (!(stream >> name >> record.position.x >> record.position.y >> record.position.z))
            return false;

        if (name == "SmallCube")
            record.type = SmallCube;
        else if (name == "LargeCube") 
            record.type = LargeCube;
        else if (name == "PlayerSpawn") 
            record.type = PlayerSpawn;
        else if (name == "CameraSpawn") 
            record.type = CameraSpawn;
        else if (name == "BowlingPin") record.type = BowlingPin;
        else if (name == "Fountain") record.type = Fountain;
        else if (name == "SparkWire") record.type = SparkWire;
        else if (name == "BowlingBall") {
            record.type = BowlingBall;
            if (hasBall || !(stream >> record.diameter) ||
                !std::isfinite(record.diameter) || record.diameter <= 0) return false;
            hasBall = true;
        }
        else return false;
        if (stream >> extra) return false;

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
        world.PlaceObject(record.type, record.position, record.diameter);
    }
    return true;
}
