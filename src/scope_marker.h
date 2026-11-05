#pragma once
#include <cstddef>
#include <string>
#include <vector>

struct MarkerData {
    std::string name;
    std::string category;
    double milliseconds = 0.0;
    int depth = 0;
};

class ScopeMarker {
private:
    size_t index;
    double startTime;
    static std::vector<MarkerData> markers;
    static std::vector<MarkerData> previousMarkers;
    static int depth;
public:
    ScopeMarker(const std::string& name, const std::string& category);
    ~ScopeMarker();

    // Маркер не копіюємо: кожному конструктору відповідає один деструктор.
    ScopeMarker(const ScopeMarker&) = delete;
    ScopeMarker& operator=(const ScopeMarker&) = delete;

    static void BeginFrame();
    static void DrawMarkers();
};