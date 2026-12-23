# Clear implicit built-in rules
.SUFFIXES:

# Check PSL1GHT
ifeq ($(strip $(PSL1GHT)),)
$(error Please set PSL1GHT in your environment)
endif

# PS3 package metadata
TITLE       := PS3 Cloud Gaming
APPID       := PS3CLD001
CONTENTID   := UP0001-$(APPID)_00-0000000000000000
ICON0       := ICON0.PNG

# Build configuration
TARGET      := ps3_cloud_gaming
BUILD       := build
SOURCES     := source
DATA        :=
INCLUDES    :=

CFLAGS      := -O2 -Wall -Wextra -std=gnu99 $(MACHDEP)
CXXFLAGS    := $(CFLAGS)
LDFLAGS     := -Wl,-Map,$(TARGET).map
LIBS        := -lio -llv2 -lrt

# PSL1GHT build rules
include $(PSL1GHT)/ppu_rules
