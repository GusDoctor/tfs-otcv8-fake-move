#include "otpch.h"

#include "easing.h"

#include <cctype>
#include <cmath>

namespace {

constexpr float PI = 3.14159265f;

} // namespace

double Easing::outBounce(double progress)
{
	constexpr double n1 = 7.5625;
	constexpr double d1 = 2.75;

	if (progress < 1.0 / d1) {
		return n1 * progress * progress;
	}

	if (progress < 2.0 / d1) {
		progress -= 1.5 / d1;
		return n1 * progress * progress + 0.75;
	}

	if (progress < 2.5 / d1) {
		progress -= 2.25 / d1;
		return n1 * progress * progress + 0.9375;
	}

	progress -= 2.625 / d1;
	return n1 * progress * progress + 0.984375;
}

double Easing::inSine(double progress)
{
	return 1.0 - std::cos((progress * PI) / 2.0);
}

double Easing::outSine(double progress)
{
	return std::sin((progress * PI) / 2.0);
}

double Easing::inOutSine(double progress)
{
	return -(std::cos(PI * progress) - 1.0) / 2.0;
}

double Easing::inQuad(double progress)
{
	return progress * progress;
}

double Easing::outQuad(double progress)
{
	return 1.0 - (1.0 - progress) * (1.0 - progress);
}

double Easing::inOutQuad(double progress)
{
	return progress < 0.5 ? 2.0 * progress * progress : 1.0 - std::pow(-2.0 * progress + 2.0, 2.0) / 2.0;
}

double Easing::inCubic(double progress)
{
	return progress * progress * progress;
}

double Easing::outCubic(double progress)
{
	return 1.0 - std::pow(1.0 - progress, 3.0);
}

double Easing::inOutCubic(double progress)
{
	return progress < 0.5 ? 4.0 * progress * progress * progress : 1.0 - std::pow(-2.0 * progress + 2.0, 3.0) / 2.0;
}

double Easing::inQuart(double progress)
{
	return progress * progress * progress * progress;
}

double Easing::outQuart(double progress)
{
	return 1.0 - std::pow(1.0 - progress, 4.0);
}

double Easing::inOutQuart(double progress)
{
	return progress < 0.5 ? 8.0 * progress * progress * progress * progress : 1.0 - std::pow(-2.0 * progress + 2.0, 4.0) / 2.0;
}

double Easing::inQuint(double progress)
{
	return progress * progress * progress * progress * progress;
}

double Easing::outQuint(double progress)
{
	return 1.0 - std::pow(1.0 - progress, 5.0);
}

double Easing::inOutQuint(double progress)
{
	return progress < 0.5 ? 16.0 * progress * progress * progress * progress * progress : 1.0 - std::pow(-2.0 * progress + 2.0, 5.0) / 2.0;
}

double Easing::inExpo(double progress)
{
	return progress == 0.0 ? 0.0 : std::pow(2.0, 10.0 * progress - 10.0);
}

double Easing::outExpo(double progress)
{
	return progress == 1.0 ? 1.0 : 1.0 - std::pow(2.0, -10.0 * progress);
}

double Easing::inOutExpo(double progress)
{
	if (progress == 0.0 || progress == 1.0) {
		return progress;
	}
	return progress < 0.5 ? std::pow(2.0, 20.0 * progress - 10.0) / 2.0 : (2.0 - std::pow(2.0, -20.0 * progress + 10.0)) / 2.0;
}

double Easing::inCirc(double progress)
{
	return 1.0 - std::sqrt(1.0 - progress * progress);
}

double Easing::outCirc(double progress)
{
	return std::sqrt(1.0 - std::pow(progress - 1.0, 2.0));
}

double Easing::inOutCirc(double progress)
{
	return progress < 0.5 ? (1.0 - std::sqrt(1.0 - std::pow(2.0 * progress, 2.0))) / 2.0 : (std::sqrt(1.0 - std::pow(-2.0 * progress + 2.0, 2.0)) + 1.0) / 2.0;
}

double Easing::inBack(double progress)
{
	constexpr double c1 = 1.70158;
	constexpr double c3 = c1 + 1.0;
	return c3 * progress * progress * progress - c1 * progress * progress;
}

double Easing::outBack(double progress)
{
	constexpr double c1 = 1.70158;
	constexpr double c3 = c1 + 1.0;
	return 1.0 + c3 * std::pow(progress - 1.0, 3.0) + c1 * std::pow(progress - 1.0, 2.0);
}

double Easing::inOutBack(double progress)
{
	constexpr double c1 = 1.70158;
	constexpr double c2 = c1 * 1.525;
	return progress < 0.5 ? std::pow(2.0 * progress, 2.0) * ((c2 + 1.0) * 2.0 * progress - c2) / 2.0 : (std::pow(2.0 * progress - 2.0, 2.0) * ((c2 + 1.0) * (progress * 2.0 - 2.0) + c2) + 2.0) / 2.0;
}

double Easing::inElastic(double progress)
{
	if (progress == 0.0 || progress == 1.0) {
		return progress;
	}
	const double c4 = (2.0 * PI) / 3.0;
	return -std::pow(2.0, 10.0 * progress - 10.0) * std::sin((progress * 10.0 - 10.75) * c4);
}

double Easing::outElastic(double progress)
{
	if (progress == 0.0 || progress == 1.0) {
		return progress;
	}
	const double c4 = (2.0 * PI) / 3.0;
	return std::pow(2.0, -10.0 * progress) * std::sin((progress * 10.0 - 0.75) * c4) + 1.0;
}

double Easing::inOutElastic(double progress)
{
	if (progress == 0.0 || progress == 1.0) {
		return progress;
	}
	const double c5 = (2.0 * PI) / 4.5;
	return progress < 0.5 ? -(std::pow(2.0, 20.0 * progress - 10.0) * std::sin((20.0 * progress - 11.125) * c5)) / 2.0 : (std::pow(2.0, -20.0 * progress + 10.0) * std::sin((20.0 * progress - 11.125) * c5)) / 2.0 + 1.0;
}

double Easing::inBounce(double progress)
{
	return 1.0 - outBounce(1.0 - progress);
}

double Easing::inOutBounce(double progress)
{
	return progress < 0.5 ? (1.0 - outBounce(1.0 - 2.0 * progress)) / 2.0 : (1.0 + outBounce(2.0 * progress - 1.0)) / 2.0;
}

double Easing::linear(double progress)
{
	return progress;
}

FakeMoveEasing Easing::validate(FakeMoveEasing easing)
{
	if (easing > FakeMoveEasing::InOutBounce) {
		return FakeMoveEasing::Linear;
	}
	return easing;
}

double Easing::calculate(FakeMoveEasing easing, double progress)
{
	progress = std::clamp(progress, 0.0, 1.0);

	switch (easing) {
		case FakeMoveEasing::InSine: return inSine(progress);
		case FakeMoveEasing::OutSine: return outSine(progress);
		case FakeMoveEasing::InOutSine: return inOutSine(progress);
		case FakeMoveEasing::InQuad: return inQuad(progress);
		case FakeMoveEasing::OutQuad: return outQuad(progress);
		case FakeMoveEasing::InOutQuad: return inOutQuad(progress);
		case FakeMoveEasing::InCubic: return inCubic(progress);
		case FakeMoveEasing::OutCubic: return outCubic(progress);
		case FakeMoveEasing::InOutCubic: return inOutCubic(progress);
		case FakeMoveEasing::InQuart: return inQuart(progress);
		case FakeMoveEasing::OutQuart: return outQuart(progress);
		case FakeMoveEasing::InOutQuart: return inOutQuart(progress);
		case FakeMoveEasing::InQuint: return inQuint(progress);
		case FakeMoveEasing::OutQuint: return outQuint(progress);
		case FakeMoveEasing::InOutQuint: return inOutQuint(progress);
		case FakeMoveEasing::InExpo: return inExpo(progress);
		case FakeMoveEasing::OutExpo: return outExpo(progress);
		case FakeMoveEasing::InOutExpo: return inOutExpo(progress);
		case FakeMoveEasing::InCirc: return inCirc(progress);
		case FakeMoveEasing::OutCirc: return outCirc(progress);
		case FakeMoveEasing::InOutCirc: return inOutCirc(progress);
		case FakeMoveEasing::InBack: return inBack(progress);
		case FakeMoveEasing::OutBack: return outBack(progress);
		case FakeMoveEasing::InOutBack: return inOutBack(progress);
		case FakeMoveEasing::InElastic: return inElastic(progress);
		case FakeMoveEasing::OutElastic: return outElastic(progress);
		case FakeMoveEasing::InOutElastic: return inOutElastic(progress);
		case FakeMoveEasing::InBounce: return inBounce(progress);
		case FakeMoveEasing::OutBounce: return outBounce(progress);
		case FakeMoveEasing::InOutBounce: return inOutBounce(progress);
		case FakeMoveEasing::Linear:
		default: return linear(progress);
	}
}

FakeMoveEasing Easing::fromString(std::string name)
{
	std::transform(name.begin(), name.end(), name.begin(), [](unsigned char character) {
		return static_cast<char>(std::tolower(character));
	});

	if (name == "insine")
		return FakeMoveEasing::InSine;
	if (name == "outsine")
		return FakeMoveEasing::OutSine;
	if (name == "inoutsine")
		return FakeMoveEasing::InOutSine;
	if (name == "inquad")
		return FakeMoveEasing::InQuad;
	if (name == "outquad")
		return FakeMoveEasing::OutQuad;
	if (name == "inoutquad")
		return FakeMoveEasing::InOutQuad;
	if (name == "incubic")
		return FakeMoveEasing::InCubic;
	if (name == "outcubic")
		return FakeMoveEasing::OutCubic;
	if (name == "inoutcubic")
		return FakeMoveEasing::InOutCubic;
	if (name == "inquart")
		return FakeMoveEasing::InQuart;
	if (name == "outquart")
		return FakeMoveEasing::OutQuart;
	if (name == "inoutquart")
		return FakeMoveEasing::InOutQuart;
	if (name == "inquint")
		return FakeMoveEasing::InQuint;
	if (name == "outquint")
		return FakeMoveEasing::OutQuint;
	if (name == "inoutquint")
		return FakeMoveEasing::InOutQuint;
	if (name == "inexpo")
		return FakeMoveEasing::InExpo;
	if (name == "outexpo")
		return FakeMoveEasing::OutExpo;
	if (name == "inoutexpo")
		return FakeMoveEasing::InOutExpo;
	if (name == "incirc")
		return FakeMoveEasing::InCirc;
	if (name == "outcirc")
		return FakeMoveEasing::OutCirc;
	if (name == "inoutcirc")
		return FakeMoveEasing::InOutCirc;
	if (name == "inback")
		return FakeMoveEasing::InBack;
	if (name == "outback")
		return FakeMoveEasing::OutBack;
	if (name == "inoutback")
		return FakeMoveEasing::InOutBack;
	if (name == "inelastic")
		return FakeMoveEasing::InElastic;
	if (name == "outelastic")
		return FakeMoveEasing::OutElastic;
	if (name == "inoutelastic")
		return FakeMoveEasing::InOutElastic;
	if (name == "inbounce")
		return FakeMoveEasing::InBounce;
	if (name == "outbounce")
		return FakeMoveEasing::OutBounce;
	if (name == "inoutbounce")
		return FakeMoveEasing::InOutBounce;
		
	return FakeMoveEasing::Linear;
}
