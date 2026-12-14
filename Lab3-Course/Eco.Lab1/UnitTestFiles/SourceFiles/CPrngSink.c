/* Адаптация CROOTSink.c. Copyright (c) 2016 Vladimir Bashev. All rights reserved. */
#include "CPrngSink.h"
#include <stdio.h>
int16_t ECOCALLMETHOD CPrngSink_QueryInterface(struct IEcoPseudoRandomEvents* me, const UGUID* riid, void** ppv) {
    if (!me || !riid || !ppv) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoPseudoRandomEvents)) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }
    *ppv = 0;
    return ERR_ECO_NOINTERFACE;
}

uint32_t ECOCALLMETHOD CPrngSink_AddRef(struct IEcoPseudoRandomEvents* me) {
    CPrngSink* pCMe = (CPrngSink*)me;
    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    pCMe->m_cRef++;
    return pCMe->m_cRef;
}

uint32_t ECOCALLMETHOD CPrngSink_Release(struct IEcoPseudoRandomEvents* me) {
    /* Оба приёмника живут на стеке клиента до освобождения генераторов. */
    return --((CPrngSink*)me)->m_cRef;
}

IEcoUnknown* sources[2];
const char* names[] = {"Fibonacci", "Galois"};
const uint32_t masks[] = {0x80200003u, 0xd0000001u};
const uint32_t states[][3] = {{1, 3, 6}, {1, 0xd0000001u, 0xb8000001u}};

static int sourceIndex(IEcoUnknown* source) { return source == sources[0] ? 0 : source == sources[1] ? 1 : -1; }
static int16_t ECOCALLMETHOD OnInit(IEcoPseudoRandomEvents* me, IEcoUnknown* source, uint16_t bits, uint64_t seed, uint64_t taps) {
    CPrngSink* sink = (CPrngSink*)me;
    int i = sourceIndex(source);
    if (i < 0 || bits != 32 || seed != 1 || taps != masks[i]) sink->valid = 0;
    else {
        ++sink->init[i];
        printf("%s %s OnInitialized\n", sink->name, names[i]);
    }
    return 0;
}
static int16_t ECOCALLMETHOD OnStep(IEcoPseudoRandomEvents* me, IEcoUnknown* source, uint64_t before, uint16_t feedback, uint64_t after) {
    CPrngSink* sink = (CPrngSink*)me;
    int i = sourceIndex(source);
    unsigned step;
    if (i < 0) { sink->valid = 0; return 0; }
    step = sink->steps[i]++;
    if (step > 1 || before != states[i][step] || after != states[i][step+1] ||
        feedback != ((i ? before : after) & 1)) sink->valid = 0;
    printf("%s %s OnStep %08lX -> %08lX\n", sink->name, names[i], (unsigned long)before, (unsigned long)after);
    return 0;
}
IEcoPseudoRandomEventsVTbl sinkTable = {
    CPrngSink_QueryInterface, CPrngSink_AddRef, CPrngSink_Release, OnInit, OnStep
};

