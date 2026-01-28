#include <Arduino.h>

#ifdef ARDUINO_XIAO_ESP32C6
#include <driver/ledc.h>
#endif

#include "MCLed.h"

// Global PWM properties.
const int pwmMinPwr = 0;
const int pwmMaxPwr = 255;
const int freq = 4000;
const int resolution_bits = 8;

MCLedBase::MCLedBase(int pwmChannel, int pin, bool inverted)
	: _pwmChannel{pwmChannel}, _pin{pin}, _inverted{inverted}
{
	init();
}

// Returns the pin number the LED is attached to.
int MCLedBase::GetPin()
{
	return _pin;
}

void MCLedBase::SetCurrentPwrPerc(int16_t pwrPerc)
{
	// Control pin polarity.
	// int pinValue = digitalRead(_pin);
	// if (pinValue != (_inverted ? HIGH : LOW))
	// {
	//     digitalWrite(_pin, _inverted ? HIGH : LOW);
	// }

#ifdef ARDUINO_XIAO_ESP32C6
    ledc_set_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)_pwmChannel, mapPwrPercToRaw(pwrPerc));
    ledc_update_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)_pwmChannel);
#else
	ledcWrite(_pwmChannel, mapPwrPercToRaw(pwrPerc));
#endif
}

void MCLedBase::init()
{
	pinMode(_pin, OUTPUT);

#ifdef ARDUINO_XIAO_ESP32C6
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .duty_resolution  = LEDC_TIMER_8_BIT,
        .timer_num        = (ledc_timer_t)(_pwmChannel % 4),
        .freq_hz          = freq,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t ledc_channel = {
        .gpio_num       = _pin,
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = (ledc_channel_t)_pwmChannel,
        .intr_type      = LEDC_INTR_DISABLE,
        .timer_sel      = (ledc_timer_t)(_pwmChannel % 4),
        .duty           = 0,
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);
#else
	// Initialize channel.
	ledcSetup(_pwmChannel, freq, resolution_bits);

	// Attach pin to channel.
	ledcAttachPin(_pin, _pwmChannel);
#endif

	// Initialize the pin so it's off.
	digitalWrite(_pin, _inverted ? HIGH : LOW);
}

int16_t MCLedBase::mapPwrPercToRaw(int pwrPerc)
{
	// Map absolute perc (no matter the direction) to raw channel pwr.
	return map(abs(pwrPerc), 0, 100, pwmMinPwr, pwmMaxPwr);
}