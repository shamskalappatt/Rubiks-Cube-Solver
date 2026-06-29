#include "DButils.h"

bool save_db(const vector<int8_t>& db, const string& filename)
{
    ofstream f(filename, ios::binary);
    if(!f) return false;
    f.write(reinterpret_cast<const char*>(db.data()), db.size());
    return true;
}

bool load_db(vector<int8_t>& db, const string& filename)
{
    ifstream f(filename, ios::binary);
    if(!f) return false;

    f.seekg(0, ios::end);
    size_t sz = f.tellg();
    f.seekg(0, ios::beg);

    db.resize(sz);
    f.read(reinterpret_cast<char*>(db.data()), sz);

    return f.good();
}