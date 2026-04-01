include Commons.mk
 
SUBDIRS := $(MAIN_PATH)$(MAIN_PROJECT)/logger \
		   $(MAIN_PATH)$(MAIN_PROJECT)/sqlite3 \
		   $(MAIN_PATH)$(MAIN_PROJECT)/web_common \
		   $(MAIN_PATH)tests \

define run_recursive
    @for dir in $(SUBDIRS); do \
        if [ -f $$dir/Makefile ]; then \
            $(MAKE) -C $$dir $(1); \
        fi \
    done
endef

.PHONY: all clear init build test install uninstall

all: init build test

clear:
	rm -rf $(RESULT_PATH)
	$(call run_recursive,clear)

init:
	mkdir -p $(RESULT_PATH) $(RESULT_DATA) $(RESULT_INCLUDE) $(RESULT_OBJ) $(RESULT_BIN) $(RESULT_LIB) $(TEST_OBJ_DIR) $(RESULT_SCRIPTS)
	$(call run_recursive,init)

build:
	$(call run_recursive,build)

test:
	$(call run_recursive,test)

install:
	mkdir -p $(INSTALL_PATH) $(INSTALL_BIN) $(INSTALL_LIB) $(INSTALL_SBIN) $(LOG_DIR) $(ETC_DIR)
	cp -P $(RESULT_BIN)/* $(INSTALL_BIN) 2>/dev/null || true
	cp -P $(RESULT_LIB)/* $(INSTALL_LIB) 2>/dev/null || true
	cp -P $(RESULT_SCRIPTS)/* $(INSTALL_SBIN) 2>/dev/null || true
	@if [ -w $(SYMLINK_TARGET) ] || [ -w $(dir $(SYMLINK_TARGET)) ]; then \
		ln -sf $(INSTALL_BIN)/$(MAIN_PROJECT) $(SYMLINK_TARGET); \
	fi

uninstall:
	rm -f $(INSTALL_BIN)/* $(INSTALL_LIB)/* $(INSTALL_SBIN)/*
	rmdir $(INSTALL_BIN) $(INSTALL_LIB) $(INSTALL_SBIN) 2>/dev/null || true
	rmdir $(LOG_DIR) $(ETC_DIR) 2>/dev/null || true
	rmdir $(INSTALL_PATH) 2>/dev/null || true