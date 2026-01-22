#include "BLEDeviceCallbacks.h"
#include "BLEHub.h"
#include "NimBLEDevice.h"
#include "log4MC.h"
#include <Arduino.h>

BLEDeviceCallbacks::BLEDeviceCallbacks(std::vector<BLEHub *> hubs) : BLEAdvertisedDeviceCallbacks()
{
	_hubs = hubs;
}

// Called for each advertising BLE server.
void BLEDeviceCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice)
{
	// In scan mode (no hubs pre-configured), just log every device found.
	if (_hubs.empty()) {
		log4MC::vlogf(LOG_INFO, "BLE : Discovered hub in scan mode: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());
		return;
	}

	// We have found a device, let's see if it has an address we are looking for.
	for (BLEHub *hub : _hubs) {
		if (advertisedDevice->getAddress().equals(*hub->_config->DeviceAddress)) {
			log4MC::vlogf(LOG_INFO, "BLE : Discovered hub: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());

			hub->_advertisedDevice = advertisedDevice;
			hub->_isDiscovered = true;

			return;
		}
	}

	log4MC::vlogf(LOG_INFO, "BLE : Discovered unknown device: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());
}

// Called for each advertising BLE server.
void BLEDeviceCallbacks::onDiscovered(NimBLEAdvertisedDevice *advertisedDevice)
{
	// In scan mode (no hubs pre-configured), just log every device found.
	if (_hubs.empty()) {
		log4MC::vlogf(LOG_INFO, "BLE : onDiscovered: hub in scan mode: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());
		return;
	}

	// We have found a device, let's see if it has an address we are looking for.
	for (BLEHub *hub : _hubs) {
		if (advertisedDevice->getAddress().equals(*hub->_config->DeviceAddress)) {
			log4MC::vlogf(LOG_INFO, "BLE : onDiscovered: Discovered hub: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());

			hub->_advertisedDevice = advertisedDevice;
			hub->_isDiscovered = true;

			return;
		}
	}

	log4MC::vlogf(LOG_INFO, "BLE : onDiscovered: unknown device: %s (%s).", advertisedDevice->getName().c_str(), advertisedDevice->getAddress().toString().c_str());
}