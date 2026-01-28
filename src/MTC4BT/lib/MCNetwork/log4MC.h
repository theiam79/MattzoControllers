#pragma once

#include <Arduino.h>
#ifndef ARDUINO_XIAO_ESP32C6
#include <Syslog.h>	 // Syslog library.
#include <WiFiUdp.h> // UDP library required for Syslog.
#else
#define LOG_EMERG 0
#define LOG_ALERT 1
#define LOG_CRIT 2
#define LOG_ERR 3
#define LOG_WARNING 4
#define LOG_NOTICE 5
#define LOG_INFO 6
#define LOG_DEBUG 7
#define LOG_MASK(level) (1 << (level))
#endif

#include "MCLoggingConfiguration.h"

#ifdef MC_DEBUG
#define MC_LOG_DEBUG(...) log4MC::vlogf(LOG_DEBUG, __VA_ARGS__)
#else
#define MC_LOG_DEBUG(...)
#endif

#ifdef MC_INFO
#define MC_LOG_INFO(...) log4MC::vlogf(LOG_INFO, __VA_ARGS__)
#else
#define MC_LOG_INFO(...)
#endif

class log4MC
{
  public:
	// Setup the logger.
	static void Setup(const char *hostName, MCLoggingConfiguration *config);
	static void wifiIsConnected(bool connected);
	static void vlogf(uint8_t level, const char *fmt, ...);
	static void log(uint8_t level, const char *message);
	static void debug(const char *message);
	static void info(const char *message);
	static void info(String message);
	static void warn(const char *message);
	static void error(const char *message);
	static void fatal(const char *message);

  private:
	static void logMessage(uint8_t level, char *message);
	static void setLogMask(uint8_t priMask);
	static uint8_t getLogMask();
	static const char *levelToText(int level);

	static MCLoggingConfiguration *_config;
	static bool _connected;
	static uint8_t _priMask;
#ifndef ARDUINO_XIAO_ESP32C6
	static WiFiUDP _udpClient;
	static Syslog syslog;
#endif
	static unsigned int lineNo;
};
