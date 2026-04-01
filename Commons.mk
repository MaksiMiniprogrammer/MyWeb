MAIN_PROJECT := main

MAIN_PATH := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

RESULT_PATH		:= $(MAIN_PATH)_result
RESULT_BIN  	:= $(RESULT_PATH)/bin
RESULT_INCLUDE	:= $(RESULT_PATH)/include
RESULT_OBJ		:= $(RESULT_PATH)/obj
RESULT_LIB		:= $(RESULT_PATH)/lib
RESULT_DATA		:= $(RESULT_PATH)/data
RESULT_SCRIPTS	:= $(RESULT_PATH)/scripts

LIB_PREFIX  	:= lib
SH_LIB_SUFFIX	:= .so
ST_LIB_SUFFIX	:= .a

CSS			= gcc
CXX 		= g++
CXXFLAGS 	= -Wall -g -Wextra -fPIC -I$(RESULT_INCLUDE) -MMD -MP
LDFLAGS 	= -shared 
LLIBS		= -lsqlite3 -lpthread 
LPATH		= -L$(RESULT_LIB) -Wl,-rpath,'$$ORIGIN/../lib'

INSTALL_PATH = /opt/$(MAIN_PROJECT)
INSTALL_BIN = $(INSTALL_PATH)/bin
INSTALL_LIB = $(INSTALL_PATH)/lib
INSTALL_SBIN = $(INSTALL_PATH)/sbin
LOG_DIR = /var/log/$(MAIN_PROJECT)
ETC_DIR = /etc/$(MAIN_PROJECT)
SYMLINK_TARGET := /usr/local/bin/$(MAIN_PROJECT)