POINTING_DEVICE_DRIVER = custom
I2C_DRIVER_REQUIRED = yes

# Detect the USB host on VBUS_DET (GP10) instead of waiting for USB enumeration.
OPT_DEFS += -DUSB_VBUS_PIN=10U

SRC += mtch6102.c
