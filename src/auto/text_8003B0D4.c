// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

#include "JSystem/JAudio/JASFakeMatch.h"

class JASPoolObj4_FSA;
class JAIStream;
class JAISeq;
class JAISe;

// The file only holds the __sinit these seven pool definitions produce.
template <>
JASMemPool<JASPoolObj4_FSA> JASPoolAllocObject<JASPoolObj4_FSA>::memPool_;
template <>
JASMemPool<JAIStream> JASPoolAllocObject<JAIStream>::memPool_;
template <>
JASMemPool<JAISeq> JASPoolAllocObject<JAISeq>::memPool_;
template <>
JASMemPool<JAISe> JASPoolAllocObject<JAISe>::memPool_;
