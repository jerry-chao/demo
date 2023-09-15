#pragma once
#include <stdio.h>
#include <string>
extern FILE *logfile;
extern char time_str[100];

void get_time_str();


#define LOG(...) get_time_str(); fprintf(logfile, __VA_ARGS__); printf(__VA_ARGS__); fflush(logfile);