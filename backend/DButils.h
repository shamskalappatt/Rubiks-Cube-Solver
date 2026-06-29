#pragma once

#include "cube.h"
#include<fstream>

bool save_db(const vector<int8_t>& db, const string& filename);
bool load_db(vector<int8_t>& db, const string& filename);