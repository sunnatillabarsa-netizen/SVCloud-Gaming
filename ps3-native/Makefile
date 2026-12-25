
# Clear implicit rules
.SUFFIXES:

# Check PSL1GHT
ifeq ($(strip $(PSL1GHT)),)
$(error Please set PSL1GHT in your environment)
endif

# Tiny3D configuration
TINY3D_PREFIX ?= $(PORTLIBS)
ifeq ($(strip $(TINY3D_PREFIX)),)
$(error PORTLIBS is not set. Set PORTLIBS to your PS3 portlibs directory)
endif

# PS3 package metadata
TITLE       := PS3 Cloud Gaming
APPID       := PS3CLD001
CONTENTID   := UP0001-$(APPID)_00-0000000000000000
ICON0       := $(CURDIR)/ICON0.PNG

# Include PSL1GHT rules
include $(PSL1GHT)/ppu_rules

# Project configuration
TARGET      := ps3_cloud_gaming
BUILD       := build
SOURCES     := source
DATA        :=
INCLUDES    :=

CFLAGS      := -O2 -Wall -Wextra -std=gnu99 $(MACHDEP) $(LIBPSL1GHT_INC)
CXXFLAGS    := $(CFLAGS)
LDFLAGS     := $(MACHDEP) -Wl,-Map,$(TARGET).map
LIBS        := -L$(TINY3D_PREFIX)/lib -ltiny3d -lio -llv2 -lrt

# Build configuration
ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT := $(CURDIR)/$(TARGET)
export VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR := $(CURDIR)/$(BUILD)
export BUILDDIR := $(CURDIR)/$(BUILD)

CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))

ifeq ($(strip $(CPPFILES)),)
export LD := $(CC)
else
export LD := $(CXX)
endif

export OFILES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o)

export INCLUDE := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
                  $(LIBPSL1GHT_INC) \
                  -I$(TINY3D_PREFIX)/include \
                  -I$(CURDIR)/$(BUILD)

.PHONY: all clean pkg

all: $(BUILD) $(OUTPUT).self

pkg: $(BUILD) $(OUTPUT).pkg

$(BUILD):
	mkdir -p $@
	$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	rm -rf $(BUILD) *.elf *.self *.pkg *.map

else

DEPENDS := $(OFILES:.o=.d)

.PHONY: all

all: $(OUTPUT).self

$(OUTPUT).self: $(OUTPUT).elf

$(OUTPUT).elf: $(OFILES)

-include $(DEPENDS)

endif
