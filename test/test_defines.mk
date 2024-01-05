MACHINE = $(shell $(CC) -dumpmachine)

ifndef GMAP_VERSION
GMAP_VERSION = prpl
endif

SRCDIR = $(realpath ../../src)
OBJDIR = $(realpath ../../output/$(MACHINE)/coverage)
INCDIR = $(realpath ../../include ../../include_priv ../include  ../common)
MOCK_SRCDIR = $(realpath ../common)

HEADERS = $(wildcard $(INCDIR)/$(TARGET)/*.h)
SOURCES = $(wildcard $(SRCDIR)/gmap*.c) \
				  $(wildcard $(SRCDIR)/$(GMAP_VERSION)/gmap*.c) \
                  $(wildcard $(MOCK_SRCDIR)/*.c) \
				  $(wildcard $(MOCK_SRCDIR)/common_$(GMAP_VERSION)/*.c)

CFLAGS += -Werror -Wall -Wextra -Wno-attributes \
          --std=gnu99 -g3 -Wmissing-declarations \
		  $(addprefix -I ,$(INCDIR)) \
		  -fprofile-arcs -ftest-coverage \
		  -fkeep-inline-functions -fkeep-static-functions \
		  $(shell pkg-config --cflags cmocka) 
LDFLAGS += -fprofile-arcs -ftest-coverage \
           -fkeep-inline-functions -fkeep-static-functions \
		   $(shell pkg-config --libs cmocka) -lamxc -lamxo -lamxd -lamxp -lamxb -lsahtrace
