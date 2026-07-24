#ifndef EASING_H
#define EASING_H

#include "global.h"

class Easing
{
public:
    static double calculate(Otc::FakeMoveEasing easing, double progress);
    static Otc::FakeMoveEasing fromString(std::string name);

    static double inSine(double progress);
    static double outSine(double progress);
    static double inOutSine(double progress);
    static double inQuad(double progress);
    static double outQuad(double progress);
    static double inOutQuad(double progress);
    static double inCubic(double progress);
    static double outCubic(double progress);
    static double inOutCubic(double progress);
    static double inQuart(double progress);
    static double outQuart(double progress);
    static double inOutQuart(double progress);
    static double inQuint(double progress);
    static double outQuint(double progress);
    static double inOutQuint(double progress);
    static double inExpo(double progress);
    static double outExpo(double progress);
    static double inOutExpo(double progress);
    static double inCirc(double progress);
    static double outCirc(double progress);
    static double inOutCirc(double progress);
    static double inBack(double progress);
    static double outBack(double progress);
    static double inOutBack(double progress);
    static double inElastic(double progress);
    static double outElastic(double progress);
    static double inOutElastic(double progress);
    static double inBounce(double progress);
    static double outBounce(double progress);
    static double inOutBounce(double progress);
    static double linear(double progress);
};

#endif
