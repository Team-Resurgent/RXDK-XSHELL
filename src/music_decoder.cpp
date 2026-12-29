// The OGG Vorbis decoder behind the theme music, in a file of its own: it
// defines names that would clash with XShell's.
#define STB_VORBIS_NO_PUSHDATA_API
#include "../third_party/stb/stb_vorbis.c"
