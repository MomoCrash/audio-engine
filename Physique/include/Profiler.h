#pragma once

#include <chrono>
#include <string>
#include <unordered_map>

//#define PROFILING
#ifdef PROFILING
#define PROFILER_START(name, message) Profiler::NewTask(name, message)
#define PROFILER_END(name) Profiler::EndTask(name)
#define PROFILER_CLEAR(name) Profiler::Clear()
#else
#define PROFILER_START(name, message)       ;
#define PROFILER_END(name)                  ;
#define PROFILER_CLEAR(name)                ;
#endif

struct Task
{
    std::string Name;
    std::chrono::high_resolution_clock::time_point Start;

    Task(std::string name, std::chrono::high_resolution_clock::time_point start) : Name(name), Start(start) {}
};

struct Profiler
{
    static void Clear();

    static void NewTask(std::string id, std::string message = "");
    static void EndTask(std::string id);

private:
    static std::unordered_map<std::string, Task>* m_tasks;
};

