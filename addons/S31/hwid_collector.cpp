#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "hwid_collector.h"
#include <windows.h>
#include <iphlpapi.h>
#include <intrin.h>
#include <cstring>
namespace s31 {
namespace {
struct Sha1 {
uint32_t h[5];
uint64_t len;
uint8_t buf[64];
size_t buflen;
Sha1() : h{0x67452301u,0xefcdab89u,0x98badcfeu,0x10325476u,0xc3d2e1f0u}, len(0), buflen(0) {}
static uint32_t rol(uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }
void block(const uint8_t* p) {
uint32_t w[80];
for (int i = 0; i < 16; i++) w[i] = ((uint32_t)p[i*4] << 24) | ((uint32_t)p[i*4+1] << 16) | ((uint32_t)p[i*4+2] << 8) | p[i*4+3];
for (int i = 16; i < 80; i++) w[i] = rol(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
for (int i = 0; i < 80; i++) {
uint32_t f, k;
if (i < 20) { f = (b & c) | ((~b) & d); k = 0x5a827999u; }
else if (i < 40) { f = b ^ c ^ d; k = 0x6ed9eba1u; }
else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8f1bbcdcu; }
else { f = b ^ c ^ d; k = 0xca62c1d6u; }
uint32_t t = rol(a, 5) + f + e + k + w[i];
e = d; d = c; c = rol(b, 30); b = a; a = t;
}
h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
}
void update(const void* data, size_t n) {
const uint8_t* p = static_cast<const uint8_t*>(data);
len += n;
while (n) {
size_t take = 64 - buflen;
if (take > n) take = n;
memcpy(buf + buflen, p, take);
buflen += take; p += take; n -= take;
if (buflen == 64) { block(buf); buflen = 0; }
}
}
void result(uint8_t out[20]) {
uint64_t bits = len * 8;
uint8_t pad[64];
memset(pad, 0, sizeof(pad));
pad[0] = 0x80;
size_t npad = (buflen < 56) ? (56 - buflen) : (120 - buflen);
update(pad, npad);
uint8_t tail[8];
for (int i = 0; i < 8; i++) tail[i] = (uint8_t)(bits >> (56 - 8 * i));
update(tail, 8);
for (int i = 0; i < 5; i++) {
out[i*4] = (uint8_t)(h[i] >> 24);
out[i*4+1] = (uint8_t)(h[i] >> 16);
out[i*4+2] = (uint8_t)(h[i] >> 8);
out[i*4+3] = (uint8_t)h[i];
}
}
};
const uint32_t kVendor[16] = {
0x000569u,0x000c29u,0x001c14u,0x005056u,0x0003ffu,0x000d3au,0x00125au,0x00155du,
0x0017fau,0x001dd8u,0x002248u,0x0025aeu,0x0050f2u,0x001c42u,0x0021f6u,0u
};
size_t g_start = 0;
typedef BOOL (WINAPI *FnGetComputerNameW)(LPWSTR, LPDWORD);
typedef UINT (WINAPI *FnGetWindowsDirectoryW)(LPWSTR, UINT);
typedef BOOL (WINAPI *FnGetVolumeInformationW)(LPCWSTR, LPWSTR, DWORD, LPDWORD, LPDWORD, LPDWORD, LPWSTR, DWORD);
typedef DWORD (WINAPI *FnGetAdaptersInfo)(PIP_ADAPTER_INFO, PULONG);
template<typename T> T resolve(HMODULE m, const char* n) {
FARPROC p = GetProcAddress(m, n);
T t;
memcpy(&t, &p, sizeof(t));
return t;
}
std::vector<uint8_t> hostBytes() {
std::vector<uint8_t> out;
HMODULE k = LoadLibraryA("kernel32.dll");
if (!k) return out;
FnGetComputerNameW fn = resolve<FnGetComputerNameW>(k, "GetComputerNameW");
if (fn) {
wchar_t b[32] = {0};
DWORD n = 32;
if (fn(b, &n) && n > 0 && n <= 32) {
const uint8_t* p = reinterpret_cast<const uint8_t*>(b);
out.assign(p, p + n * sizeof(wchar_t));
}
}
FreeLibrary(k);
return out;
}
std::vector<uint8_t> hddBytes() {
std::vector<uint8_t> out;
HMODULE k = LoadLibraryA("kernel32.dll");
if (!k) return out;
FnGetWindowsDirectoryW gw = resolve<FnGetWindowsDirectoryW>(k, "GetWindowsDirectoryW");
FnGetVolumeInformationW gv = resolve<FnGetVolumeInformationW>(k, "GetVolumeInformationW");
if (gw && gv) {
wchar_t b[MAX_PATH] = {0};
UINT r = gw(b, MAX_PATH);
if (r > 0 && r < MAX_PATH && b[1] == L':' && b[2] == L'\\') {
b[3] = 0;
DWORD serial = 0;
if (gv(b, NULL, 0, &serial, NULL, NULL, NULL, 0)) {
out.resize(4);
memcpy(out.data(), &serial, 4);
}
}
}
FreeLibrary(k);
return out;
}
std::vector<std::vector<uint8_t>> macBytes() {
std::vector<std::vector<uint8_t>> out;
HMODULE ip = LoadLibraryA("iphlpapi.dll");
if (!ip) return out;
FnGetAdaptersInfo fn = resolve<FnGetAdaptersInfo>(ip, "GetAdaptersInfo");
if (fn) {
ULONG len = 0;
if (fn(NULL, &len) == ERROR_BUFFER_OVERFLOW && len > 0 && len < (16u * 1024u * 1024u)) {
std::vector<uint8_t> buf(len);
if (fn(reinterpret_cast<PIP_ADAPTER_INFO>(buf.data()), &len) == ERROR_SUCCESS) {
PIP_ADAPTER_INFO a = reinterpret_cast<PIP_ADAPTER_INFO>(buf.data());
size_t added = 0, guard = 0;
std::vector<uint8_t> last;
while (a && guard++ < 256) {
if (a->AddressLength >= 3 && a->AddressLength <= 8) {
last.assign(a->Address, a->Address + a->AddressLength);
uint32_t dw = ((uint32_t)a->Address[0] << 16) | ((uint32_t)a->Address[1] << 8) | a->Address[2];
bool skip = false;
for (uint32_t o : kVendor) { if (o && dw == o) { skip = true; break; } }
if (!skip) { out.push_back(last); added++; }
}
a = a->Next;
}
if (added == 0 && !last.empty()) out.push_back(last);
}
}
}
FreeLibrary(ip);
return out;
}
void addBlock(std::vector<uint32_t>& blocks, size_t start, uint32_t block) {
if (blocks.size() == kMaxBlocks) return;
for (size_t i = blocks.size(); i > start; i--) {
uint32_t prev = blocks[i - 1];
if (prev == block) return;
if ((prev & kTypeMask) != (block & kTypeMask)) break;
}
blocks.push_back(block);
}
uint32_t cpuBlockValue(uint8_t method) {
int info[4];
__cpuid(info, 1);
if ((info[0] & 0xff0) == 0xfe0) info[0] ^= 0x20;
info[1] &= 0x00ffffff;
if (method == 2) info[2] = 0;
else if (method == 1) info[2] &= ~(1 << 27);
return blockOf(info, 16, BLOCK_CPU);
}
}
uint32_t blockOf(const void* data, size_t size, uint32_t type) {
if (!data || size == 0) return 0;
Sha1 s;
s.update(data, size);
uint8_t d[20];
s.result(d);
uint32_t b = ((uint32_t)d[0] << 24) | ((uint32_t)d[1] << 16) | ((uint32_t)d[2] << 8) | d[3];
b &= ~kTypeMask;
b |= type & kTypeMask;
return b;
}
std::vector<uint32_t> collectInternal() {
std::vector<uint32_t> blocks;
blocks.reserve(kMaxBlocks);
addBlock(blocks, 0, cpuBlockValue(0));
addBlock(blocks, 0, cpuBlockValue(1));
size_t start = blocks.size();
addBlock(blocks, start, cpuBlockValue(2));
std::vector<uint8_t> h = hostBytes();
if (!h.empty()) addBlock(blocks, start, blockOf(h.data(), h.size(), BLOCK_HOST));
std::vector<uint8_t> v = hddBytes();
if (!v.empty()) addBlock(blocks, start, blockOf(v.data(), v.size(), BLOCK_HDD));
std::vector<std::vector<uint8_t>> ms = macBytes();
for (const auto& m : ms) if (!m.empty()) addBlock(blocks, start, blockOf(m.data(), m.size(), BLOCK_MAC));
g_start = start;
return blocks;
}
size_t startBlock() {
return g_start;
}
std::string encode(const std::vector<uint32_t>& blocks, size_t start) {
std::vector<uint8_t> b;
for (size_t i = start; i < blocks.size(); i++) {
uint32_t v = blocks[i];
b.push_back((uint8_t)v);
b.push_back((uint8_t)(v >> 8));
b.push_back((uint8_t)(v >> 16));
b.push_back((uint8_t)(v >> 24));
}
static const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
std::string o;
for (size_t i = 0; i < b.size(); i += 3) {
uint32_t v = ((uint32_t)b[i] << 16) | ((i + 1 < b.size() ? (uint32_t)b[i+1] << 8 : 0u)) | (i + 2 < b.size() ? (uint32_t)b[i+2] : 0u);
o.push_back(a[(v >> 18) & 63]);
o.push_back(a[(v >> 12) & 63]);
o.push_back(i + 1 < b.size() ? a[(v >> 6) & 63] : '=');
o.push_back(i + 2 < b.size() ? a[v & 63] : '=');
}
return o;
}
std::string currentHwid() {
std::vector<uint32_t> blocks = collectInternal();
if (blocks.size() <= g_start) return std::string();
return encode(blocks, g_start);
}
bool isCorrect(const std::vector<uint8_t>& probe) {
if (probe.empty() || (probe.size() & 3)) return false;
std::vector<uint32_t> internal = collectInternal();
bool eq[4] = {false, false, false, false};
bool found[4] = {false, false, false, false};
size_t words = probe.size() / 4;
for (uint32_t id1 : internal) {
if ((id1 & kTypeMask) < 4) found[id1 & kTypeMask] = true;
for (size_t i = 0; i < words; i++) {
uint32_t id2 = (uint32_t)probe[i*4] | ((uint32_t)probe[i*4+1] << 8) | ((uint32_t)probe[i*4+2] << 16) | ((uint32_t)probe[i*4+3] << 24);
if (id1 == id2) { if ((id1 & kTypeMask) < 4) eq[id1 & kTypeMask] = true; break; }
}
}
if (!eq[0]) return false;
size_t n = 0, c = 0;
for (size_t i = 0; i < 4; i++) { if (found[i]) c++; if (eq[i]) n++; }
return (n == c) || (n >= 3);
}
void rawInputs(std::vector<uint32_t>& cpuid1, std::vector<uint8_t>& host, uint32_t& volumeSerial, std::vector<std::vector<uint8_t>>& macs) {
int info[4];
__cpuid(info, 1);
for (int i = 0; i < 4; i++) cpuid1.push_back((uint32_t)info[i]);
host = hostBytes();
std::vector<uint8_t> v = hddBytes();
volumeSerial = 0;
if (v.size() == 4) memcpy(&volumeSerial, v.data(), 4);
macs = macBytes();
}
}
