#include "registry.h"
#include "storage.h"
#include "binary_storage.h"
#include <sstream>
#include <fstream>
#include <cstdio>
#include <utility>
#include <stdexcept>
#include <iostream>
#ifdef USE_GTEST
#include <gtest/gtest.h>
#define CHECK(x) ASSERT_TRUE((x))
#define CASE(name) TEST(Structures, name)
#else
#define CHECK(x) do { if (!(x)) throw std::runtime_error(#x); } while (false)
#define CASE(name) void name()
#endif
bool processCommand(const char*, Registry&, const char*);
int appMain(int, char**);
using V = std::vector<std::string>;

CASE(ArrayOperations) {
    Array a(3);
    CHECK(a.values().empty());
    a.addAtEnd("a"); a.addAtEnd("c"); a.addAtIndex(1,"b");
    a.addAtEnd("ignored"); a.addAtIndex(-1,"ignored"); a.addAtIndex(1,"ignored");
    CHECK(a.values()==V({"a","b","c"})); CHECK(a.getSize()==3);
    CHECK(a.get(1)=="b"); CHECK(a.get(-1)==""); CHECK(a.get(3)=="");
    a.removeAt(-1); a.removeAt(1); a.replace(1,"d"); a.replace(9,"?");
    CHECK(a.values()==V({"a","d"}));
    std::ostringstream out; a.print(out); CHECK(out.str()=="a d \n");
    Array b(a); b.replace(0,"x"); CHECK(a.get(0)=="a");
    b=a; b=b; CHECK(b.values()==a.values());
    Array c(std::move(b)); CHECK(c.values()==a.values()); CHECK(b.values().empty());
    b=std::move(c); Array& same=b; b=std::move(same); CHECK(b.values()==a.values());
    b.loadValues({"1","2","3","4"}); CHECK(b.getSize()==3);
}
template<class L> void exerciseList() {
    L l;
    l.removeHead(); l.removeTail(); l.removeAfterHead(); l.removeBeforeTail();
    l.removeBeforeValue("x"); l.removeAfterValue("x"); l.removeByValue("x");
    CHECK(l.searchByValue("x")==-1);
    l.addAfterHead("b"); l.addBeforeTail("a"); l.addTail("d"); l.addAfterHead("x"); l.addBeforeTail("c");
    CHECK(l.values()==V({"a","x","b","c","d"})); CHECK(l.getSize()==5);
    l.removeAfterHead(); l.removeBeforeTail();
    CHECK(l.values()==V({"a","b","d"})); CHECK(l.searchByValue("b")==1);
    l.removeBeforeValue("d"); l.removeAfterValue("a");
    CHECK(l.values()==V({"a"})); l.removeTail(); CHECK(l.getSize()==0);
    l.addHead("b"); l.addTail("c"); l.removeBeforeValue("c");
    l.addHead("a"); l.removeAfterHead(); l.removeByValue("a"); CHECK(l.values().empty());
    l.addTail("a"); l.addTail("b"); l.addTail("c"); l.removeByValue("b"); l.removeByValue("c");
    l.removeByValue("x"); l.removeBeforeValue("a"); l.removeAfterValue("a");
    l.removeBeforeTail(); CHECK(l.getSize()==0);
}
CASE(Lists) {
    exerciseList<SList>(); exerciseList<DList>();
    SList s; s.addTail("a"); s.addTail("b");
    DList d; d.addTail("a"); d.addTail("b");
    std::ostringstream a,b,c,e; s.print(a); s.printWithIndices(b); d.printForward(c); d.printBackward(e);
    CHECK(a.str()=="a b \n"); CHECK(b.str()=="[0]=a [1]=b \n"); CHECK(c.str()==a.str()); CHECK(e.str()=="b a \n");
}
CASE(StackQueue) {
    Stack s; Queue q;
    CHECK(s.pop()==""); CHECK(q.pop()==""); CHECK(s.peek()==""); CHECK(q.getFront()=="");
    s.push("a"); s.push("b"); q.push("a"); q.push("b");
    CHECK(s.peek()=="b"); CHECK(q.getFront()=="a"); CHECK(s.getSize()==2); CHECK(q.getSize()==2);
    CHECK(s.values()==V({"b","a"})); CHECK(q.values()==V({"a","b"}));
    std::ostringstream a,b; s.print(a); q.print(b); CHECK(a.str()=="b a \n"); CHECK(b.str()=="a b \n");
    CHECK(s.pop()=="b"); CHECK(s.pop()=="a"); CHECK(q.pop()=="a"); CHECK(q.pop()=="b");
    q.push("c"); CHECK(q.pop()=="c"); s.push("c");
}
CASE(Hash) {
    for(int method: {1,2}) {
        HashTable h(2,method);
        CHECK(!h.search("missing")); CHECK(h.get("missing")==""); h.remove("missing");
        for(int i=0;i<60;++i) h.insert(std::to_string(i),"val");
        CHECK(h.getSize()==60); CHECK(h.getCollisions()>0);
        h.remove("0"); h.insert("1","new"); CHECK(h.getSize()==59); CHECK(h.get("1")=="new");
        CHECK(!h.search("0")); CHECK(h.search("1")); CHECK(h.items().size()==59);
        for(int i=1;i<60;++i) CHECK(h.search(std::to_string(i)));
    }
    HashTable collision(11,1);
    collision.insert("a","first"); collision.insert("l","second");
    collision.remove("a"); collision.insert("l","changed");
    CHECK(collision.getSize()==1); CHECK(collision.get("l")=="changed");
}
CASE(Tree) {
    CompleteBinaryTree t; CHECK(t.isComplete()); CHECK(!t.search("x")); CHECK(!t.remove("x"));
    for(auto v: {"d","b","f","a","c","e","g"}) CHECK(t.insert(v));
    CHECK(!t.insert("d")); CHECK(t.isComplete()); CHECK(t.getSize()==7);
    CHECK(t.search("g")); CHECK(!t.search("z")); CHECK(t.getElement(0)=="d"); CHECK(t.getElement(-1)=="");
    CHECK(t.getElements()==V({"d","b","a","c","f","e","g"}));
    t.print(); t.printPre(); t.printIn(); t.printPost();
    CHECK(t.remove("d")); CHECK(!t.search("d")); CHECK(t.remove("a")); CHECK(t.remove("b"));
    CHECK(!t.remove("z")); t.clear(); CHECK(t.getSize()==0);
    t.insert("a"); t.insert("b"); CHECK(!t.isComplete()); t.clear();
    t.insert("b"); t.insert("a"); CHECK(t.remove("b")); CHECK(t.search("a"));
}
CASE(RegistryStorageCLI) {
    // Сохраняем вывод команд вместо печати в терминал.
    struct OutputCapture {
        std::ostringstream output;
        std::streambuf* previous = std::cout.rdbuf(output.rdbuf());
        ~OutputCapture() { std::cout.rdbuf(previous); }
    } capture;
    const char* file="test-data.tmp";
    Registry r; regInit(r); CHECK(!regFind(r,"none"));
    const char* commands[]={
        "MPUSH m a","MPUSHAT m 0 b","MSET m 1 c","MGET m 0","MLEN m","MPRINT m","MDEL m 1",
        "FPUSH f a","FADDH f b","FADDAH f x","FADDBT f y","FGET f x","FLEN f","FPRINT f","FDEL f x","FDELH f","FDELT f",
        "LPUSH l a","LADDH l b","LADDAH l x","LADDBF l y","LGET l x","LLEN l","LPRINT l","LPRINTB l","LDELBEFORE l x","LDELAFTER l x","LDEL l x","LDELH l","LDELT l",
        "SPUSH s a","SPUSH s b","SPEEK s","SLEN s","SPRINT s","SPOP s",
        "QPUSH q a","QPUSH q b","QPEEK q","QLEN q","QPRINT q","QPOP q",
        "HPUT h a b","HGET h a","HLEN h","HPRINT h","HDEL h a","HPUT h k v",
        "TINSERT t d","TINSERT t b","TINSERT t f","TGET t b","ISMEMBER t b","TCHECK t","TPRE t","TIN t","TPOST t","TPRINT t",
        "PRINT","SAVE","LOAD","HELP","INVALID","","MPUSH h a",
        "MGET missing 0","FGET missing x","LGET missing x","SPOP missing","QPOP missing","HGET missing k","TPRINT missing"
    };
    for(auto cmd:commands) processCommand(cmd,r,file);
    CHECK(regFind(r,"h")->ht.get("k")=="v");
    CHECK(regFind(r,"m")->arr.get(0)=="b");
    CHECK(regFind(r,"s")->st.peek()=="a"); CHECK(regFind(r,"q")->q.getFront()=="b");
    CHECK(regFind(r,"t")->tr.search("f"));
    CHECK(regGetOrCreate(r,"m",'M')==regFind(r,"m")); CHECK(!regGetOrCreate(r,"m",'S'));
    regFree(r); CHECK(r.count==0);
    loadRegistry("missing-file-for-test",r);
    saveRegistry("/nonexistent-directory/test",r);
    { std::ofstream out(file); out << "\ninvalid\nx: bad\nM_data : a,b\n"; }
    loadRegistry(file,r); CHECK(regFind(r,"data")->arr.get(1)=="b"); regFree(r);
    char arg0[]="app", arg1[]="--file", arg2[]="test-data.tmp", arg3[]="--query", arg4[]="MPUSH data c";
    char* args[]={arg0,arg1,arg2,arg3,arg4}; CHECK(appMain(5,args)==0);
    std::istringstream input("\nMPUSH data d\nEXIT\n"); auto* old=std::cin.rdbuf(input.rdbuf());
    int status=appMain(3,args); std::cin.rdbuf(old); CHECK(status==0);
    std::remove(file);
    const std::string output = capture.output.str();
    const char* expectedErrors[] = {
        "ERROR: unknown command 'INVALID'",
        "ERROR: name 'h' already used for another type",
        "ERROR: array 'missing' not found",
        "ERROR: forward list 'missing' not found",
        "ERROR: doubly list 'missing' not found",
        "ERROR: stack 'missing' not found",
        "ERROR: queue 'missing' not found",
        "ERROR: hash table 'missing' not found",
        "ERROR: tree 'missing' not found",
        "ERROR: name 'm' already used for another type",
        "ERROR: cannot save"
    };
    for (const char* error : expectedErrors)
        CHECK(output.find(error) != std::string::npos);
}
CASE(BinaryStorage) {
    Registry r; regInit(r);
    const char* file="data-test.bin";
    regCreate(r,"array",'M')->arr.addAtEnd("a,b");
    regCreate(r,"slist",'F')->fl.addTail("f");
    regCreate(r,"dlist",'L')->dl.addTail("l");
    auto* st=regCreate(r,"stack",'S'); st->st.push("a"); st->st.push("b");
    regCreate(r,"queue",'Q')->q.push("q");
    regCreate(r,"hash",'H')->ht.insert("key=,","value,");
    auto* tr=regCreate(r,"tree",'T'); tr->tr.insert("b"); tr->tr.insert("a"); tr->tr.insert("c");
    saveRegistry(file,r);
    regFree(r); loadRegistry(file,r);
    CHECK(r.count==7);
    CHECK(regFind(r,"array")->arr.get(0)=="a,b");
    CHECK(regFind(r,"slist")->fl.values()==V({"f"}));
    CHECK(regFind(r,"dlist")->dl.values()==V({"l"}));
    CHECK(regFind(r,"stack")->st.values()==V({"b","a"}));
    CHECK(regFind(r,"queue")->q.getFront()=="q");
    CHECK(regFind(r,"hash")->ht.get("key=,")=="value,");
    CHECK(regFind(r,"tree")->tr.isComplete());
    CHECK(!loadBinary("does-not-exist.bin",r));
    CHECK(!saveBinary("/nonexistent-directory/no.bin",r));
    { std::ofstream f(file,std::ios::binary); f << "bad"; }
    CHECK(!loadBinary(file,r)); CHECK(r.count==7);
    regFree(r); std::remove(file);
}
#ifndef USE_GTEST
int main() {
    ArrayOperations(); Lists(); StackQueue(); Hash(); Tree(); RegistryStorageCLI(); BinaryStorage();
    std::cout << "All 7 test groups passed\n";
}
#endif
