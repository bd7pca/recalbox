#!/usr/bin/env python3
import os

class Vulkan:

    @staticmethod
    def vulkanAvailable():
        return os.path.exists("/usr/lib/libvulkan.so")
