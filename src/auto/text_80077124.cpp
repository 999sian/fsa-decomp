// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).
class JPABaseEmitter;

class JPAEmitterCallBack {
public:
    virtual ~JPAEmitterCallBack();
    virtual void execute(JPABaseEmitter*);
};

void JPAEmitterCallBack::execute(JPABaseEmitter*) {}
