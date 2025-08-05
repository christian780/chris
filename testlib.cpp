#include <libusb.h>
#include <iostream>

int main() {
    libusb_context *ctx = nullptr;
    libusb_device **devs = nullptr;

    int res = libusb_init(&ctx);
    if (res < 0) {
        std::cerr << "libusb init failed: " << libusb_error_name(res) << std::endl;
        return 1;
    }

    ssize_t count = libusb_get_device_list(ctx, &devs);
    if (count < 0) {
        std::cerr << "Failed to get USB device list: " << libusb_error_name(count) << std::endl;
        libusb_exit(ctx);
        return 1;
    }

    std::cout << "Found " << count << " USB devices:\n";
    for (ssize_t i = 0; i < count; ++i) {
        libusb_device *device = devs[i];
        libusb_device_descriptor desc;

        if (libusb_get_device_descriptor(device, &desc) == 0) {
            std::cout << "Device " << i + 1
                      << ": Vendor ID = " << std::hex << desc.idVendor
                      << ", Product ID = " << desc.idProduct << std::dec << std::endl;
        }
    }

    libusb_free_device_list(devs, 1);
    libusb_exit(ctx);
    return 0;
}
