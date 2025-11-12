/**
 * @file loader_example.cpp
 * @brief Example: Load GenTL Producer dynamically at runtime using GenTLLoader
 */

#include <iostream>
#include <memory>
#include "GenTLLoader.h"

using namespace camera_service::infrastructure;

int main(int argc, char* argv[]) {
    std::cout << "=== GenTL Dynamic Loading Example ===" << std::endl;

    // Determine .cti path
    std::string cti_path;
    if (argc > 1) {
        cti_path = argv[1];
    } else {
        // Default to build output (relative to examples directory in build)
        cti_path = "../src/libFpgaCXP.cti";
    }

    std::cout << "\nLoading GenTL Producer from: " << cti_path << std::endl;

    // Load the producer
    std::unique_ptr<GenTLLoader> gentl;
    try {
        auto result = GenTLLoader::load(cti_path);
        if (result.isError()) {
            std::cerr << "Failed to load producer: " << result.error() << std::endl;
            return 1;
        }
        gentl = std::move(result.value());
        std::cout << "Producer loaded successfully!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to load producer: " << e.what() << std::endl;
        return 1;
    }

    // Now use the GenTL API through function pointers
    GenTL::GC_ERROR err;
    GenTL::TL_HANDLE tlh = nullptr;

    std::cout << "\nInitializing GenTL library..." << std::endl;
    err = gentl->GCInitLib();
    if (err != GenTL::GC_ERR_SUCCESS) {
        std::cerr << "GCInitLib failed with error: " << err << std::endl;
        return 1;
    }
    std::cout << "Library initialized" << std::endl;

    std::cout << "\nOpening Transport Layer..." << std::endl;
    err = gentl->TLOpen(&tlh);
    if (err != GenTL::GC_ERR_SUCCESS) {
        std::cerr << "TLOpen failed with error: " << err << std::endl;
        gentl->GCCloseLib();
        return 1;
    }
    std::cout << "Transport Layer opened" << std::endl;

    // Get TL info
    char buffer[256];
    size_t size = sizeof(buffer);
    GenTL::INFO_DATATYPE type;

    err = gentl->TLGetInfo(tlh, GenTL::TL_INFO_ID, &type, buffer, &size);
    if (err == GenTL::GC_ERR_SUCCESS) {
        std::cout << "\nTransport Layer ID: " << buffer << std::endl;
    }

    size = sizeof(buffer);
    err = gentl->TLGetInfo(tlh, GenTL::TL_INFO_VENDOR, &type, buffer, &size);
    if (err == GenTL::GC_ERR_SUCCESS) {
        std::cout << "Vendor: " << buffer << std::endl;
    }

    // Enumerate interfaces
    uint32_t numInterfaces = 0;
    err = gentl->TLGetNumInterfaces(tlh, &numInterfaces);
    if (err == GenTL::GC_ERR_SUCCESS) {
        std::cout << "\nFound " << numInterfaces << " interface(s)" << std::endl;
    }

    // Cleanup
    std::cout << "\nCleaning up..." << std::endl;
    gentl->TLClose(tlh);
    gentl->GCCloseLib();

    std::cout << "\n=== Example Complete ===" << std::endl;
    std::cout << "Producer will be unloaded when gentl goes out of scope" << std::endl;

    return 0;
}
