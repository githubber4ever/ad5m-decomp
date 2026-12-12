include $(sort $(wildcard $(BR2_EXTERNAL_AD5M_STOCK_PATH)/package/*/*.mk))

# Linaro GCC 5.3.1 defaults to -std=gnu++98; python-greenlet 3.x requires C++11.
PYTHON_GREENLET_ENV += CXXFLAGS="$(TARGET_CXXFLAGS) -std=gnu++11"
