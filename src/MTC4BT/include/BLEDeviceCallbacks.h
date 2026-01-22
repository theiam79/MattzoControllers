#pragma once

#include "BLEHub.h"
#include "NimBLEDevice.h"

class BLEDeviceCallbacks : public BLEAdvertisedDeviceCallbacks
{
  public:
	BLEDeviceCallbacks(std::vector<BLEHub *> hubs);

  private:
	void onResult(NimBLEAdvertisedDevice *advertisedDevice);
	void onDiscovered(NimBLEAdvertisedDevice* advertisedDevice);

	std::vector<BLEHub *> _hubs;
};