#ifndef PROMOTION_H
#define PROMOTION_H

#include <string>
#include <ctime>

// 活动类（抽象基类）
class Promotion {
protected:
    std::string label;
    std::time_t startTime;
    std::time_t endTime;

public:
    Promotion(const std::string& label, std::time_t start, std::time_t end);

    virtual ~Promotion();

    bool isValid() const;

    virtual std::string getLabel() const = 0;
};

#endif