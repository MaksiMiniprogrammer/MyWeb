include ../Commons.mk

TARGET = tests
TEST_BIN = $(RESULT_BIN)/$(TARGET)

TEST_SOURCES = $(wildcard $(MAIN_PATH)$(TARGET)/*.cpp)
TEST_OBJECTS = $(patsubst $(MAIN_PATH)$(TARGET)/%.cpp,$(RESULT_OBJ)/$(TARGET)/%.o,$(TEST_SOURCES))
TEST_DEPENDS = $(TEST_OBJECTS:.o=.d)

LDLIBS += -lweb_common -lgtest

-include $(TEST_DEPENDS)

all: init build test

init:
	mkdir -p $(RESULT_OBJ)/$(TARGET)

build: $(TEST_BIN)

test:
	$(TEST_BIN)

$(TEST_BIN): $(TEST_OBJECTS)
	$(CXX) $(TEST_OBJECTS) $(LPATH) $(LDLIBS) -o $@

$(RESULT_OBJ)/$(TARGET)/%.o: $(MAIN_PATH)$(TARGET)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clear:
	rm -rf $(RESULT_OBJ)/$(TARGET)
	rm -f $(TEST_BIN)             

.PHONY: all clear init build run_test
