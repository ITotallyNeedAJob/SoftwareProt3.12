#pragma once
#include <cstdint>
union n09_u8;
union n09_u16;
union n09_u32;
union n09_u64;
struct n09_any {
    operator uint32_t() const;
    operator n09_u8() const;
    operator n09_u16() const;
    operator n09_u32() const;
    operator n09_u64() const;
    template <class T> operator T *() const;
};
union n09_u8 {
    uint8_t value;
    uint8_t _0_1_;
    n09_u8() : value(0) {}
    n09_u8(uint8_t v) : value(v) {}
    operator uint8_t() const { return value; }
};
union n09_u16 {
    uint16_t value;
    uint8_t _0_1_;
    uint16_t _0_2_;
    uint16_t _1_2_;
    n09_u16() : value(0) {}
    n09_u16(uint16_t v) : value(v) {}
    operator uint16_t() const { return value; }
};
union n09_u32 {
    uint32_t value;
    uint8_t _0_1_;
    uint16_t _0_2_;
    uint32_t _1_3_;
    uint32_t _2_2_;
    uint32_t _4_4_;
    n09_u32() : value(0) {}
    n09_u32(uint32_t v) : value(v) {}
    template <class T> n09_u32(T *p) : value((uint32_t)(uintptr_t)p) {}
    operator uint32_t() const { return value; }
    template <class T> operator T *() const;
};
union n09_u64 {
    uint64_t value;
    uint8_t _0_1_;
    uint32_t _1_3_;
    uint32_t _4_4_;
    uint32_t _0_4_;
    n09_u64() : value(0) {}
    n09_u64(uint64_t v) : value(v) {}
    template <class T> n09_u64(T *p) : value((uint64_t)(uintptr_t)p) {}
    operator uint64_t() const { return value; }
    template <class T> operator T *() const;
};
typedef n09_u8 undefined1;
typedef n09_u8 undefined;
typedef n09_u8 byte;
typedef n09_u16 undefined2;
typedef n09_u16 ushort;
typedef n09_u32 undefined4;
typedef n09_u32 uint;
typedef n09_u64 undefined6;
typedef n09_u64 undefined8;
typedef n09_u64 uint6;
typedef n09_u64 ulonglong;
typedef long long longlong;
typedef n09_any code(...);
n09_any CONCAT11(...);
n09_any CONCAT31(...);
n09_any CONCAT44(...);
extern "C" {
extern n09_u32 iRam025e276c;
extern n09_u32 iRam025e86d4;
extern n09_u32 uRam025cbeb4;
extern n09_u32 uRam025e2768;
extern n09_u8 stack0x00000000;
extern n09_u8 stack0x00000008;
extern n09_u8 stack0xfffffffc;
n09_any swi(...);
n09_any func_0x007c3650(...);
n09_any func_0x007c5ce0(...);
n09_any func_0x007c9e20(...);
n09_any func_0x007cc3c0(...);
n09_any func_0x007cc400(...);
n09_any func_0x007cc5c0(...);
n09_any func_0x007d15d0(...);
n09_any func_0x007d9710(...);
n09_any func_0x007dc630(...);
n09_any func_0x007e0030(...);
n09_any func_0x007e18c0(...);
n09_any func_0x00804a80(...);
n09_any func_0x0084afb0(...);
n09_any func_0x00e2b1e0(...);
n09_any func_0x00e48670(...);
n09_any func_0x00e4aac0(...);
n09_any func_0x00e4ae60(...);
n09_any func_0x00e4bb70(...);
n09_any func_0x00e4d000(...);
n09_any func_0x00e4dca0(...);
n09_any func_0x00e4f850(...);
n09_any func_0x00e4fbe0(...);
n09_any func_0x00e4ffd0(...);
n09_any func_0x00e51110(...);
n09_any func_0x00e51250(...);
n09_any func_0x00e519c0(...);
n09_any func_0x00e53310(...);
n09_any func_0x00e533e0(...);
n09_any func_0x00e53b60(...);
n09_any func_0x00e53f00(...);
n09_any func_0x00e5a260(...);
n09_any func_0x00e5de30(...);
n09_any func_0x00e5ea60(...);
n09_any func_0x00e5f240(...);
n09_any func_0x00e5f8c0(...);
n09_any func_0x00e646d0(...);
n09_any func_0x00e649a0(...);
n09_any func_0x00e64cf0(...);
n09_any func_0x00e653d0(...);
n09_any func_0x00e6d8a0(...);
n09_any func_0x00e7c9c0(...);
n09_any func_0x00e7d9b0(...);
n09_any func_0x00e7f4a0(...);
n09_any func_0x00e80ae0(...);
n09_any func_0x00eaa760(...);
n09_any func_0x00ec0e70(...);
n09_any func_0x00ec0f30(...);
n09_any func_0x00ec4e70(...);
n09_any func_0x00ec4ee0(...);
n09_any func_0x00ec5510(...);
n09_any func_0x00ec55e0(...);
n09_any func_0x00ec5be0(...);
n09_any func_0x00ec5eb0(...);
n09_any func_0x00ec6310(...);
n09_any func_0x00ec63b0(...);
n09_any func_0x00f2abc0(...);
n09_any func_0x00f2c150(...);
n09_any func_0x010ccc80(...);
n09_any func_0x010eb9a0(...);
n09_any func_0x010eb9b0(...);
n09_any func_0x010ee910(...);
n09_any func_0x010eeb40(...);
n09_any func_0x010eec50(...);
n09_any func_0x010ef180(...);
n09_any func_0x010ef1b0(...);
n09_any func_0x010f05f0(...);
n09_any func_0x010f0660(...);
n09_any func_0x010f0680(...);
n09_any func_0x010f0860(...);
n09_any func_0x010f09e0(...);
n09_any func_0x010f0a70(...);
n09_any func_0x010f1210(...);
n09_any func_0x010f1370(...);
n09_any func_0x010f1420(...);
n09_any func_0x010f14d0(...);
n09_any func_0x010f1530(...);
n09_any func_0x010f15b0(...);
n09_any func_0x010f1630(...);
n09_any func_0x01107270(...);
n09_any func_0x01107440(...);
n09_any func_0x011076d0(...);
n09_any func_0x01107960(...);
n09_any func_0x011079c0(...);
n09_any func_0x01107fb0(...);
n09_any func_0x01108360(...);
n09_any func_0x01108500(...);
n09_any func_0x01108b90(...);
n09_any func_0x01108c10(...);
n09_any func_0x01108de0(...);
n09_any func_0x0114030a(...);
n09_any func_0x0114033a(...);
n09_any func_0x01140356(...);
n09_any func_0x01140beb(...);
n09_any func_0x01140c35(...);
n09_any func_0x01142788(...);
n09_any func_0x01142ba0(...);
n09_any func_0x01143120(...);
n09_any func_0x01143c8e(...);
n09_any func_0x01146f18(...);
n09_any func_0x01153af4(...);
n09_any func_0x01158c99(...);
n09_any func_0x027c1a8b(...);
n09_any func_0x02a6907e(...);
n09_any func_0x02b39626(...);
n09_any func_0x02c55a68(...);
n09_any func_0x02cb7454(...);
n09_any func_0x02da08df(...);
n09_any func_0x02eda7eb(...);
n09_any func_0x02f5bd83(...);
n09_any func_0x02fabb10(...);
n09_any func_0x0304a29a(...);
}
