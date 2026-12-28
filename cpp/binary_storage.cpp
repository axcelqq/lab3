#include "binary_storage.h"
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <cstring>

namespace {
const uint32_t limit = 1000000;
void writeNumber(std::ostream& out, uint32_t n) {
    for (int i = 0; i < 4; ++i) out.put(static_cast<char>((n >> (8*i)) & 255));
}
uint32_t readNumber(std::istream& in) {
    uint32_t n = 0;
    for (int i = 0; i < 4; ++i) {
        int c = in.get();
        if (c == EOF) throw std::runtime_error("truncated file");
        n |= static_cast<uint32_t>(c) << (8*i);
    }
    if (n > limit) throw std::runtime_error("length limit");
    return n;
}
void writeString(std::ostream& out, const std::string& value) {
    writeNumber(out, static_cast<uint32_t>(value.size()));
    out.write(value.data(), value.size());
}
std::string readString(std::istream& in) {
    std::string value(readNumber(in), '\0');
    if (!value.empty() && !in.read(&value[0],value.size()))
        throw std::runtime_error("truncated string");
    return value;
}
}
bool saveBinary(const char* filename, Registry& r) {
    std::ofstream out(filename,std::ios::binary);
    if (!out) return false;
    out.write("DSB1",4);
    writeNumber(out,r.count);
    for (Entry* e=r.head;e;e=e->next) {
        out.put(e->type);
        writeString(out,e->name);
        std::vector<std::string> values;
        switch (e->type) {
            case 'M': values=e->arr.values(); break;
            case 'F': values=e->fl.values(); break;
            case 'L': values=e->dl.values(); break;
            case 'S': values=e->st.values(); values=std::vector<std::string>(values.rbegin(),values.rend()); break;
            case 'Q': values=e->q.values(); break;
            case 'T': values=e->tr.getElements(); break;
            case 'H':
                for (const auto& pair:e->ht.items()) {
                    values.push_back(pair.first); values.push_back(pair.second);
                }
                break;
            default: return false;
        }
        writeNumber(out,static_cast<uint32_t>(values.size()));
        for(const auto& v:values) writeString(out,v);
    }
    return static_cast<bool>(out);
}
bool loadBinary(const char* filename, Registry& r) {
    std::ifstream in(filename,std::ios::binary);
    if (!in) return false;
    Registry tmp; regInit(tmp);
    try {
        char magic[4];
        if (!in.read(magic,4) || std::memcmp(magic,"DSB1",4)!=0)
            throw std::runtime_error("incorrect format");
        uint32_t count=readNumber(in);
        for(uint32_t i=0;i<count;++i) {
            int type=in.get();
            if (type==EOF || !std::strchr("MFLSQTH",type) || type==0)
                throw std::runtime_error("incorrect type");
            std::string name=readString(in);
            if(name.empty() || name.size()>63 || name.find('\0')!=std::string::npos || regFind(tmp,name.c_str()))
                throw std::runtime_error("incorrect name");
            Entry* e=regCreate(tmp,name.c_str(),static_cast<char>(type));
            uint32_t n=readNumber(in);
            if(type=='H' && n%2) throw std::runtime_error("incorrect hash items");
            for(uint32_t j=0;j<n;++j) {
                std::string v=readString(in);
                switch(type) {
                    case 'M': e->arr.addAtEnd(v); break;
                    case 'F': e->fl.addTail(v); break;
                    case 'L': e->dl.addTail(v); break;
                    case 'S': e->st.push(v); break;
                    case 'Q': e->q.push(v); break;
                    case 'T': e->tr.insert(v); break;
                    case 'H': e->ht.insert(v,readString(in)); ++j; break;
                }
            }
        }
        if(in.peek()!=EOF) throw std::runtime_error("extra data");
    } catch (const std::exception&) {
        regFree(tmp);
        return false;
    }
    regFree(r); r=tmp;
    return true;
}
