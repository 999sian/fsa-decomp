// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014f2ec-0x8014f314 (1 functions). split_file divides it into the game's real files.

extern "C" int fn_8014F078(unsigned char* envelope);
extern "C" int fn_8014F2EC(unsigned char* envelope) {
    envelope[1] = 0;
    return fn_8014F078(envelope);
}
