include ../../Commons.mk

TARGET = logger
TARGET_LIB = $(RESULT_LIB)/$(LIB_PREFIX)$(TARGET)$(SH_LIB_SUFFIX)

SOURCES = $(wildcard $(MAIN_PATH)$(MAIN_PROJECT)/$(TARGET)/src/*.cpp)
OBJECTS = $(patsubst $(MAIN_PATH)$(MAIN_PROJECT)/$(TARGET)/src/%.cpp,$(RESULT_OBJ)/$(TARGET)/%.o,$(SOURCES))
DEPENDS = $(OBJECTS:.o=.d)

all: clear init build test

-include $(DEPENDS)

init:
	mkdir -p $(RESULT_INCLUDE)/$(TARGET)
	mkdir -p $(RESULT_OBJ)/$(TARGET)
	cp -ru $(MAIN_PATH)$(MAIN_PROJECT)/$(TARGET)/include/* $(RESULT_INCLUDE)/$(TARGET)

build: $(TARGET_LIB)

test:

clear:
	rm -rf $(RESULT_OBJ)/$(TARGET)
	rm -rf $(RESULT_INCLUDE)/$(TARGET)      
	rm -f $(TARGET_LIB)

$(TARGET_LIB): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

$(RESULT_OBJ)/$(TARGET)/%.o: $(MAIN_PATH)$(MAIN_PROJECT)/$(TARGET)/src/%.cpp
	$(CXX) $(CXXFLAGS) -DSPDLOG_COMPILED_LIB -c $< -o $@

.PHONY: all clear init build test