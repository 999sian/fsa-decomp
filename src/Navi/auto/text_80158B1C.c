// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158b1c-0x80158b3c (1 functions). split_file divides it into the game's real files.

extern "C" void fn_801CEC9C(void);
// Starts sending MusyX's sound to the audio interface (fn_801CEC9C is the SDK's AIStartDMA).
extern "C" void salStartAi(void)
{
	fn_801CEC9C();
}
