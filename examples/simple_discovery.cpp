/**
 * @file simple_discovery.cpp
 * @brief Example: Discover and enumerate CoaXPress cameras using GenTL Producer
 */

#include <iostream>
#include <cstring>
#include "../src/GenTL.h"

using namespace GenTL;

void printError(const char* function, GC_ERROR error) {
    std::cerr << "ERROR: " << function << " returned " << error << std::endl;
}

int main() {
    GC_ERROR err;
    TL_HANDLE tlh = nullptr;
    IF_HANDLE ifh = nullptr;

    std::cout << "=== GenTL CoaXPress Discovery Example ===" << std::endl;

    // 1. Initialize the GenTL library
    std::cout << "\n1. Initializing GenTL library..." << std::endl;
    err = GCInitLib();
    if (err != GC_ERR_SUCCESS) {
        printError("GCInitLib", err);
        return 1;
    }
    std::cout << "   Library initialized successfully" << std::endl;

    // 2. Open Transport Layer
    std::cout << "\n2. Opening Transport Layer..." << std::endl;
    err = TLOpen(&tlh);
    if (err != GC_ERR_SUCCESS) {
        printError("TLOpen", err);
        GCCloseLib();
        return 1;
    }
    std::cout << "   Transport Layer opened" << std::endl;

    // 3. Get TL Info
    std::cout << "\n3. Transport Layer Information:" << std::endl;
    char buffer[256];
    size_t size;
    INFO_DATATYPE type;

    size = sizeof(buffer);
    err = TLGetInfo(tlh, TL_INFO_ID, &type, buffer, &size);
    if (err == GC_ERR_SUCCESS) {
        std::cout << "   ID: " << buffer << std::endl;
    }

    size = sizeof(buffer);
    err = TLGetInfo(tlh, TL_INFO_VENDOR, &type, buffer, &size);
    if (err == GC_ERR_SUCCESS) {
        std::cout << "   Vendor: " << buffer << std::endl;
    }

    size = sizeof(buffer);
    err = TLGetInfo(tlh, TL_INFO_MODEL, &type, buffer, &size);
    if (err == GC_ERR_SUCCESS) {
        std::cout << "   Model: " << buffer << std::endl;
    }

    size = sizeof(buffer);
    err = TLGetInfo(tlh, TL_INFO_VERSION, &type, buffer, &size);
    if (err == GC_ERR_SUCCESS) {
        std::cout << "   Version: " << buffer << std::endl;
    }

    // 4. Enumerate Interfaces
    std::cout << "\n4. Enumerating Interfaces..." << std::endl;
    uint32_t numInterfaces = 0;
    err = TLGetNumInterfaces(tlh, &numInterfaces);
    if (err != GC_ERR_SUCCESS) {
        printError("TLGetNumInterfaces", err);
    } else {
        std::cout << "   Found " << numInterfaces << " interface(s)" << std::endl;
    }

    if (numInterfaces == 0) {
        std::cout << "\nNo interfaces found. Exiting." << std::endl;
        TLClose(tlh);
        GCCloseLib();
        return 0;
    }

    // 5. Get first interface ID and open it
    std::cout << "\n5. Opening first interface..." << std::endl;
    char ifID[256];
    size = sizeof(ifID);
    err = TLGetInterfaceID(tlh, 0, ifID, &size);
    if (err != GC_ERR_SUCCESS) {
        printError("TLGetInterfaceID", err);
        TLClose(tlh);
        GCCloseLib();
        return 1;
    }
    std::cout << "   Interface ID: " << ifID << std::endl;

    err = TLOpenInterface(tlh, ifID, &ifh);
    if (err != GC_ERR_SUCCESS) {
        printError("TLOpenInterface", err);
        TLClose(tlh);
        GCCloseLib();
        return 1;
    }
    std::cout << "   Interface opened successfully" << std::endl;

    // 6. Update device list
    std::cout << "\n6. Updating device list..." << std::endl;
    std::cout.flush();
    bool8_t changed = false;
    err = IFUpdateDeviceList(ifh, &changed, 1000);
    if (err != GC_ERR_SUCCESS) {
        printError("IFUpdateDeviceList", err);
    } else {
        std::cout << "   Device list updated (changed: " << (changed ? "yes" : "no") << ")" << std::endl;
    }

    // 7. Enumerate devices
    std::cout << "\n7. Enumerating Devices..." << std::endl;
    uint32_t numDevices = 0;
    err = IFGetNumDevices(ifh, &numDevices);
    if (err != GC_ERR_SUCCESS) {
        printError("IFGetNumDevices", err);
    } else {
        std::cout << "   Found " << numDevices << " device(s)" << std::endl;
    }

    // 8. Get device information for each device
    for (uint32_t i = 0; i < numDevices; i++) {
        std::cout << "\n8." << (i+1) << " Device " << i << " Information:" << std::endl;

        char devID[256];
        size = sizeof(devID);
        err = IFGetDeviceID(ifh, i, devID, &size);
        if (err == GC_ERR_SUCCESS) {
            std::cout << "   Device ID: " << devID << std::endl;
        }

        size = sizeof(buffer);
        err = IFGetDeviceInfo(ifh, devID, DEVICE_INFO_VENDOR, &type, buffer, &size);
        if (err == GC_ERR_SUCCESS) {
            std::cout << "   Vendor: " << buffer << std::endl;
        }

        size = sizeof(buffer);
        err = IFGetDeviceInfo(ifh, devID, DEVICE_INFO_MODEL, &type, buffer, &size);
        if (err == GC_ERR_SUCCESS) {
            std::cout << "   Model: " << buffer << std::endl;
        }

        size = sizeof(buffer);
        err = IFGetDeviceInfo(ifh, devID, DEVICE_INFO_SERIAL_NUMBER, &type, buffer, &size);
        if (err == GC_ERR_SUCCESS) {
            std::cout << "   Serial: " << buffer << std::endl;
        }

        size = sizeof(buffer);
        err = IFGetDeviceInfo(ifh, devID, DEVICE_INFO_DISPLAYNAME, &type, buffer, &size);
        if (err == GC_ERR_SUCCESS) {
            std::cout << "   Display Name: " << buffer << std::endl;
        }
    }

    // Cleanup
    std::cout << "\n9. Cleaning up..." << std::endl;
    if (ifh) {
        IFClose(ifh);
        std::cout << "   Interface closed" << std::endl;
    }
    if (tlh) {
        TLClose(tlh);
        std::cout << "   Transport Layer closed" << std::endl;
    }
    GCCloseLib();
    std::cout << "   Library closed" << std::endl;

    std::cout << "\n=== Discovery Complete ===" << std::endl;
    return 0;
}
