const GuardRegion kGuiGuard[] = {
    { 0x63E5000, 12288, 0x104, 131072, false },
    { 0x66FB000, 8192, 0x104, 131072, false },
    { 0x69B5000, 12288, 0x104, 131072, false },
    { 0x69F5000, 12288, 0x104, 131072, false },
    { 0x6CDC000, 8192, 0x104, 131072, false },
    { 0x6DDB000, 8192, 0x104, 131072, false },
    { 0x6E15000, 12288, 0x104, 131072, false },
    { 0x6F1C000, 8192, 0x104, 131072, false },
};
const std::size_t kGuiGuardLen = 8;
const GuardRegion kGuiWriteCopy[] = {
    { 0x291C000, 49152, 0x8, 16777216, true },
    { 0x2929000, 4096, 0x8, 16777216, true },
};
const std::size_t kGuiWriteCopyLen = 2;
const GuardRegion kGuiRwx[] = {
    { 0xB01000, 10706944, 0x40, 16777216, true },
    { 0x292C000, 188416, 0x40, 16777216, true },
    { 0x2960000, 15372288, 0x40, 16777216, true },
};
const std::size_t kGuiRwxLen = 3;
const GuardRegion kConGuard[] = {
    { 0x5635000, 12288, 0x104, 131072, false },
    { 0x573B000, 8192, 0x104, 131072, false },
    { 0x5BD5000, 12288, 0x104, 131072, false },
    { 0x5CDD000, 8192, 0x104, 131072, false },
    { 0x5D15000, 12288, 0x104, 131072, false },
    { 0x5E1C000, 8192, 0x104, 131072, false },
    { 0x5E55000, 12288, 0x104, 131072, false },
    { 0x5F5C000, 8192, 0x104, 131072, false },
};
const std::size_t kConGuardLen = 8;
const GuardRegion kConWriteCopy[] = {
    { 0x21A3000, 20480, 0x8, 16777216, true },
    { 0x21A9000, 4096, 0x8, 16777216, true },
};
const std::size_t kConWriteCopyLen = 2;
const GuardRegion kConRwx[] = {
    { 0xDD1000, 3186688, 0x40, 16777216, true },
    { 0x21AA000, 188416, 0x40, 16777216, true },
    { 0x21DE000, 13647872, 0x40, 16777216, true },
};
const std::size_t kConRwxLen = 3;
