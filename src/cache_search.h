// Looking a title up in the utility partition record. No console headers, so that
// tools/test_cache_search.py can run it on the PC.
#pragma once

struct CachePartition {
    unsigned long titleId;  // 0 if the entry is free
    unsigned long unknown4;
    unsigned long inUse;
};

enum { kCachePartitions = 41 };  // as many as the record holds

// `read` fills in as ReadCachePartitions does: it sets how many titles have a
// partition, and copies their entries while there is room for them.
template <class Read> constexpr bool HasCachePartition(Read read, unsigned long titleId)
{
    CachePartition entries[kCachePartitions] = {};
    unsigned long count = 0;
    read(static_cast<CachePartition*>(0), 0ul, &count);
    if (!count)
        return false;
    // The console's code gives this list room for three and passes the size of
    // all there are, so a fourth overruns its stack. Here there is room for all.
    read(entries, static_cast<unsigned long>(sizeof(entries)), &count);
    for (unsigned long i = 0; i < count && i < kCachePartitions; ++i) {
        if (entries[i].titleId == titleId)
            return true;
    }
    return false;
}
