// 高进度计时器//微妙级
#pragma once
#include <chrono>
class timing
{
public:
	timing() {}
	~timing() {}

private:
	std::chrono::time_point<std::chrono::high_resolution_clock> time_begin;
	std::chrono::time_point<std::chrono::high_resolution_clock> time_end;

public:
	double gettime() const {
		auto duration = std::chrono::duration_cast<std::chrono::microseconds>(time_end - time_begin);
		return duration.count() / 1000000.0;
	}

public:
	void start() {
		time_begin = std::chrono::high_resolution_clock::now();
	}
	void end() {
		time_end = std::chrono::high_resolution_clock::now();
	}
};