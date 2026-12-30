#include <cstdio>
#include <fstream>
#include <string>
int cfgx_main(int argc, char** argv);
static const char kTrace[] = R"CFG({"fetches":[{"bc_rva":4096,"ln":5,"opcode":4,"bytes":"0406100000","handler_rva":4},{"bc_rva":4101,"ln":1,"opcode":53,"bytes":"35","handler_rva":5},{"bc_rva":4102,"ln":1,"opcode":1,"bytes":"01","handler_rva":1}]})CFG";
static const char kSem[] = R"CFG({"opcodes":{"01":{"mnemonic":"VM_CALL","handler_rva":"0x1"},"02":{"mnemonic":"VM_RET","handler_rva":"0x2"},"03":{"mnemonic":"VM_EXCEPT","handler_rva":"0x3"},"04":{"mnemonic":"PUSH_IMM32","handler_rva":"0x4"},"35":{"mnemonic":"VM_JMP","handler_rva":"0x5"}}})CFG";
static void emit(const char* p, const char* s) { std::ofstream f(p, std::ios::binary); f << s; }
int main() {
const char* t = "s22_trace.tmp"; const char* m = "s22_sem.tmp";
emit(t, kTrace); emit(m, kSem);
char a0[] = "cfgx"; char a3[] = "256";
char* av[4] = {a0, const_cast<char*>(t), const_cast<char*>(m), a3};
int rc = cfgx_main(4, av);
std::remove(t); std::remove(m);
std::printf("s22 cfgx rc=%d\n", rc);
return rc;
}
