// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#ifndef SPDLOG_COMPILED_LIB
#error Please define SPDLOG_COMPILED_LIB to compile this file.
#endif

#include <logger/common-inl.h>
#include <logger/details/backtracer-inl.h>
#include <logger/details/log_msg-inl.h>
#include <logger/details/log_msg_buffer-inl.h>
#include <logger/details/null_mutex.h>
#include <logger/details/os-inl.h>
#include <logger/details/registry-inl.h>
#include <logger/logger-inl.h>
#include <logger/pattern_formatter-inl.h>
#include <logger/sinks/base_sink-inl.h>
#include <logger/sinks/sink-inl.h>
#include <logger/spdlog-inl.h>

#include <mutex>

// template instantiate logger constructor with sinks init list
template SPDLOG_API spdlog::logger::logger(std::string name,
                                           sinks_init_list::iterator begin,
                                           sinks_init_list::iterator end);
template class SPDLOG_API spdlog::sinks::base_sink<std::mutex>;
template class SPDLOG_API spdlog::sinks::base_sink<spdlog::details::null_mutex>;
