#include "../include/Promotion.h"
#include <ctime>

Promotion::Promotion(const std::string& label, std::time_t start, std::time_t end)
    : label(label), startTime(start), endTime(end) {}

Promotion::~Promotion() {}

bool Promotion::isValid() const {
    std::time_t now = std::time(nullptr);
    return now >= startTime && now <= endTime;
}