#ifndef RUNTIME_BLOBS_HPP
#define RUNTIME_BLOBS_HPP
#include <cstddef>
#include <cstdint>
namespace vmpnet {
struct RuntimeBlobDesc {
    const char *name;
    int framework;
    uint32_t major;
    bool x64;
    const uint8_t *code; size_t code_size;
    const uint8_t *file; size_t file_size;
};
extern const RuntimeBlobDesc runtime_blobs[];
extern const size_t runtime_blob_count;
}
#endif
