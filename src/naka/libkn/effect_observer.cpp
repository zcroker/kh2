// kn::EffectObserver (0x135d78-0x1363a0): a list of up to 32 effects (pointer + the effect's id
// when it was added) that an owner watches. Update() drops the effects that ended or were reused.
#include "../../common/types.h"

struct AREA {
    static void* Alloc(u32 size);
    static void Free(void* p);
};
class EFFECT;
extern "C" s32 get_bit20_of_field8(EFFECT*);
u32 ryj__EFFECT__get_data(void*);

namespace kn {

struct EffectEntry {
    EFFECT* obj;
    u32 id;
};

class EffectObserver {
public:
    EffectObserver** owner;
    EffectObserver* next;
    s32 entryNum;
    EffectEntry array[32];

    EffectObserver();
    virtual ~EffectObserver();

    static void Init();
    static void Update();
    static void Create(EffectObserver** p);
    void clear();
    void update();
    void addEntry(EFFECT* e);
    void removeEntry(EFFECT* e);
    s32 getEntryNum();
    s32 getIndex(EFFECT* e);
    EFFECT* getEntry(s32 i);

    static EffectObserver* top;

    static void* operator new(unsigned int n) { return AREA::Alloc(n); }
    static void operator delete(void* p) { AREA::Free(p); }
};

EffectObserver* EffectObserver::top;

void EffectObserver::Init() { top = 0; }

void EffectObserver::Update() {
    for (EffectObserver* p = top; p; p = p->next) p->update();
}

// Creates an effect observer and stores it in the given pointer.
void EffectObserver::Create(EffectObserver** p) {
    EffectObserver* o = new EffectObserver;
    o->owner = p;
    *p = o;
}

// Creates an effect observer and adds it to the front of the observer list.
EffectObserver::EffectObserver() {
    clear();
    next = top;
    top = this;
}

// Effect observer destructor: unlinks it from the observer list and from its owner.
EffectObserver::~EffectObserver() {
    EffectObserver* prev = 0;
    for (EffectObserver* p = top; p && p != this; p = p->next) prev = p;
    if (prev) prev->next = next;
    else top = next;
    if (*owner == this) *owner = 0;
}

// Forgets all watched effects: count to 0 and all 32 object/id pairs cleared.
void EffectObserver::clear() {
    s32 i;
    entryNum = 0;
    for (i = 0; i < 32; i++) {
        array[i].obj = 0;
        array[i].id = 0;
    }
}

// Per-frame update of the effect observer: checks whether the watched effect is
// still alive and updates its state.
void EffectObserver::update() {
    EffectEntry tmp[32];
    s32 n = 0;
    s32 i;
    for (i = 0; i < entryNum; i++) {
        EFFECT* o = array[i].obj;
        u32 id = array[i].id;
        if (o && !get_bit20_of_field8(o) && ryj__EFFECT__get_data(o) == id) {
            tmp[n] = array[i];
            n++;
        }
    }
    for (i = 0; i < n; i++) array[i] = tmp[i];
    for (; i < 32; i++) {
        array[i].obj = 0;
        array[i].id = 0;
    }
    entryNum = n;
}

// Adds an effect to the effect observer's 32-entry list (removes it first; makes room
// when full).
void EffectObserver::addEntry(EFFECT* e) {
    if (!e) return;
    removeEntry(e);
    s32 n = entryNum;
    if (n == 32) {
        update();
        if (entryNum == n) removeEntry(array[0].obj);
    }
    array[entryNum].obj = e;
    s32 i = entryNum;
    array[i].id = ryj__EFFECT__get_data(e);
    entryNum++;
}

// Effect observer: removes the entry that points at effect `e` (matching id) and updates
// the list.
void EffectObserver::removeEntry(EFFECT* e) {
    for (s32 i = 0; i < entryNum; i++) {
        if (array[i].obj == e && array[i].id == ryj__EFFECT__get_data(e)) {
            array[i].obj = 0;
            array[i].id = 0;
            break;
        }
    }
    update();
}

s32 EffectObserver::getEntryNum() { return entryNum; }

// Returns the index of an observed effect (checking its data still matches), or -1.
s32 EffectObserver::getIndex(EFFECT* e) {
    s32 i;
    for (i = 0; i < entryNum; i++) {
        if (array[i].obj == e && array[i].id == ryj__EFFECT__get_data(e)) return i;
    }
    return -1;
}

// Returns the observed effect at index i, wrapping around the list.
EFFECT* EffectObserver::getEntry(s32 i) {
    s32 n = entryNum;
    if (n == 0) return 0;
    while (i < 0) i += n;
    while (i >= n) i -= n;
    return array[i].obj;
}

}  // namespace kn
