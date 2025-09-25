#pragma once

#include <chrono>

// Simple timer from start to end.
namespace Timer {
  class Timer {
  private: 
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start_time;

  public:
    Timer() : m_start_time(std::chrono::high_resolution_clock::now()) {}

    // Calculate the duration from start to when this is called.
    double elapsed() const {
      auto end = std::chrono::high_resolution_clock::now();
      std::chrono::duration<double> duration = end - m_start_time;
      return duration.count();
    }
  };
};
