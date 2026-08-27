#pragma once
#include <string>

std::string GetLatestRobloxVersionHash();
void FetchOffsets(std::string version);
bool IsVersionValid(std::string version);