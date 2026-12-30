#include "hwid_collector.h"
#include <cstdio>
#include <string>
#include <vector>
static int bv(char c) {
if (c >= 'A' && c <= 'Z') return c - 'A';
if (c >= 'a' && c <= 'z') return c - 'a' + 26;
if (c >= '0' && c <= '9') return c - '0' + 52;
if (c == '+') return 62;
if (c == '/') return 63;
return -1;
}
static std::vector<uint8_t> b64decode(const std::string& s) {
std::vector<uint8_t> o;
int acc = 0, bits = 0;
for (char c : s) {
if (c == '=') break;
int v = bv(c);
if (v < 0) continue;
acc = (acc << 6) | v;
bits += 6;
if (bits >= 8) { bits -= 8; o.push_back((uint8_t)((acc >> bits) & 0xff)); }
}
return o;
}
static void hexprint(const char* tag, const std::vector<uint8_t>& b) {
printf("%s=", tag);
for (uint8_t x : b) printf("%02x", x);
printf("\n");
}
int main() {
std::string hwid = s31::currentHwid();
printf("HWID=%s\n", hwid.c_str());
std::vector<uint8_t> own = b64decode(hwid);
hexprint("OWNBYTES", own);
printf("OWNLEN=%zu\n", own.size());
printf("OWNISCORRECT=%d\n", s31::isCorrect(own) ? 1 : 0);
std::vector<uint8_t> cap = b64decode("+L7reY1X2iCLr+TKSsVHtQ==");
hexprint("CAPBYTES", cap);
printf("CAPLEN=%zu\n", cap.size());
printf("CAPISCORRECT=%d\n", s31::isCorrect(cap) ? 1 : 0);
printf("TAGS=");
for (size_t i = 0; i + 3 < own.size(); i += 4) printf("%u", (unsigned)(own[i] & 3));
printf("\nCAPTAGS=");
for (size_t i = 0; i + 3 < cap.size(); i += 4) printf("%u", (unsigned)(cap[i] & 3));
printf("\n");
std::vector<uint32_t> cpuid1;
std::vector<uint8_t> host;
uint32_t vol = 0;
std::vector<std::vector<uint8_t>> macs;
s31::rawInputs(cpuid1, host, vol, macs);
printf("CPUID1=%08x %08x %08x %08x\n", cpuid1[0], cpuid1[1], cpuid1[2], cpuid1[3]);
hexprint("HOSTBYTES", host);
printf("VOL=%08x\n", vol);
for (size_t i = 0; i < macs.size(); i++) {
char tag[32];
snprintf(tag, sizeof(tag), "MAC%zu", i);
hexprint(tag, macs[i]);
}
printf("BLOCKS=");
std::vector<uint32_t> internal = s31::collectInternal();
for (size_t i = 0; i < internal.size(); i++) printf("%s%08x", i ? " " : "", internal[i]);
printf("\nSTART=%zu\n", s31::startBlock());
return 0;
}
