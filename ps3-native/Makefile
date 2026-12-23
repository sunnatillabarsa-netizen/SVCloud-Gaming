#---------------------------------------------------------------------------------
# Clear the implicit built in rules
#---------------------------------------------------------------------------------
.SUFFIXES:
#---------------------------------------------------------------------------------
ifeq ($(strip $(PSL1GHT)),)
$(error "Please set PSL1GHT in your environment. export PSL1GHT=<path>")
endif

#---------------------------------------------------------------------------------
# Package metadata (must be set before including ppu_rules)
#---------------------------------------------------------------------------------
TITLE       := PS3 Cloud Gaming
APPID       := PS3CLD001
CONTENTID   := UP0001-$(APPID)_00-0000000000000000
ICON0       := ICON0.PNG

#---------------------------------------------------------------------------------
# TARGET is the name of the output
# BUILD is the directory where object files & intermediate files will be placed
# SOURCES is a list of directories containing source code
#---------------------------------------------------------------------------------
TARGET      := ps3_cloud_gaming
BUILD       := build
SOURCES     := source
DATA        :=
INCLUDES    :=

CFLAGS      := -O2 -Wall -Wextra -std=gnu99 $(MACHDEP)
CXXFLAGS    := $(CFLAGS)
LDFLAGS     := $(MACHDEP) -Wl,-Map,$(notdir $@).map
LIBS        := -lio -llv2 -lrt

include $(PSL1GHT)/ppu_rules
