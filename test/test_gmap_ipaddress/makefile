include ../test_defines.mk

TARGET = run_test
SOURCES += $(wildcard ./*.c)
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.c=.o)))

LDFLAGS += -g -Wl,--wrap=amxb_add,--wrap=amxb_get,--wrap=amxb_set,--wrap=amxb_del

include ../test_targets.mk
