#include "scope_marker.h"
#include "timer.h"
#include "raylib.h"

std::vector<MarkerData> ScopeMarker::markers;
std::vector<MarkerData> ScopeMarker::previousMarkers;
int ScopeMarker::depth = 0;

ScopeMarker::ScopeMarker(const std::string& name, const std::string& category) {
    startTime = Timer::NowMilliseconds();
    for (index = 0; index < markers.size(); ++index) {
        if (markers[index].depth == depth && markers[index].name == name &&
            markers[index].category == category) {
            ++depth;
            return;
        }
    }

    MarkerData data;
    data.name = name;
    data.category = category;
    data.depth = depth;
    markers.push_back(data);
    ++depth;
}

ScopeMarker::~ScopeMarker() {
    markers[index].milliseconds += Timer::NowMilliseconds() - startTime;
    --depth;
}

void ScopeMarker::BeginFrame() {
    previousMarkers = markers;
    markers.clear();
    depth = 0;
}

void ScopeMarker::DrawMarkers() {
    DrawRectangle(10, 10, 400, 70 + 22 * (int)previousMarkers.size(), { 20, 20, 20, 220 });
    DrawText("Profiler", 20, 20, 18, SKYBLUE);
    DrawText("Block", 20, 50, 16, GRAY);
    DrawText("Category", 210, 50, 16, GRAY);
    DrawText("ms", 330, 50, 16, GRAY);

    int y = 75;
    for (const MarkerData& marker : previousMarkers) {
        DrawText(marker.name.c_str(), 20 + marker.depth * 15, y, 16, RAYWHITE);
        DrawText(marker.category.c_str(), 210, y, 16, RAYWHITE);
        DrawText(TextFormat("%.3f", marker.milliseconds), 330, y, 16, GREEN);
        y += 22;
    }
}
