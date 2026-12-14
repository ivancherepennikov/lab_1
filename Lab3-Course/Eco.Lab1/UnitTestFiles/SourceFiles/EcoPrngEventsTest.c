#include <stdio.h>
#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoList1.h"
#include "IEcoConnectionPointContainer.h"
#include "IdEcoFibonacciLFSR1.h"
#include "IdEcoGaloisLFSR1.h"
#include "IEcoPseudoRandomEvents.h"

#include "CPrngSink.h"
#include "IEcoEnumConnections.h"

static int checkConnections(IEcoConnectionPoint* point, uint32_t* cookies, unsigned expected) {
    IEcoEnumConnections* e = 0;
    EcoConnectionData cd;
    unsigned n = 0;
    int ok = 1;
    if (point->pVTbl->EnumConnections(point, &e)) return 0;
    while (e->pVTbl->Next(e, 1, &cd, 0) == 0) {
        if (n >= expected || !cd.cCookie || cd.cCookie != cookies[n]) ok = 0;
        cd.pUnk->pVTbl->Release(cd.pUnk);
        ++n;
    }
    e->pVTbl->Release(e);
    return ok && n == expected;
}

int16_t EcoMain(IEcoUnknown* system) {
    IEcoInterfaceBus1* bus = 0;
    IEcoPseudoRandom1* gen[2] = {0, 0};
    IEcoConnectionPoint* point[2] = {0, 0};
    IEcoConnectionPointContainer* container = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoConnectionPoint* found = 0;
    CPrngSink sinks[] = {{&sinkTable,1,"trace",{0,0},{0,0},1},
                    {&sinkTable,1,"audit",{0,0},{0,0},1}};
    const UGUID* ids[] = {&CID_EcoFibonacciLFSR1, &CID_EcoGaloisLFSR1, &CID_EcoList1};
    IEcoComponentFactory* factories[] = {GetIEcoComponentFactoryPtr_A0F26A7CE65B43D8B022EFFE919D0053,
        GetIEcoComponentFactoryPtr_09232D5025AE4DC5B11844D166391FF5, GetIEcoComponentFactoryPtr_53884AFC93C448ECAA929C8D3A562281};
    uint32_t cookie[2][2];
    uint64_t value;
    int i, j, passed = 0;

    if (system->pVTbl->QueryInterface(system, &IID_IEcoInterfaceBus1, (void**)&bus) != 0) goto cleanup;
    for (i = 0; i < 3; ++i)
        if (bus->pVTbl->RegisterComponent(bus, ids[i], (IEcoUnknown*)factories[i]) != 0) goto cleanup;
    for (i = 0; i < 2; ++i) {
        if (bus->pVTbl->QueryComponent(bus, ids[i], 0, &IID_IEcoPseudoRandom1, (void**)&gen[i]) != 0 ||
            gen[i]->pVTbl->QueryInterface(gen[i], &IID_IEcoUnknown, (void**)&sources[i]) != 0 ||
            gen[i]->pVTbl->QueryInterface(gen[i], &IID_IEcoConnectionPointContainer, (void**)&container) != 0 ||
            container->pVTbl->FindConnectionPoint(container, &IID_IEcoPseudoRandomEvents, &point[i]) != 0)
            goto cleanup;
        if (container->pVTbl->EnumConnectionPoints(container, &points) ||
            points->pVTbl->Next(points, 1, &found, 0) || found != point[i]) goto cleanup;
        found->pVTbl->Release(found);
        found = 0;
        points->pVTbl->Release(points);
        points = 0;
        container->pVTbl->Release(container);
        container = 0;
        for (j = 0; j < 2; ++j)
            if (point[i]->pVTbl->Advise(point[i], (IEcoUnknown*)&sinks[j], &cookie[i][j]) != 0) goto cleanup;
        if (!checkConnections(point[i], cookie[i], 2)) goto cleanup;
        if (gen[i]->pVTbl->Init(gen[i], 1, masks[i], 32) || gen[i]->pVTbl->Next(gen[i], &value) || value != states[i][1])
            goto cleanup;
    }
    puts("Unadvise audit from Galois");
    if (point[1]->pVTbl->Unadvise(point[1], cookie[1][1]) != 0) goto cleanup;
    if (!checkConnections(point[0], cookie[0], 2) || !checkConnections(point[1], cookie[1], 1)) goto cleanup;
    puts("EnumConnections: Fibonacci=2 Galois=1");
    for (i = 0; i < 2; ++i)
        if (gen[i]->pVTbl->Next(gen[i], &value) || value != states[i][2]) goto cleanup;

    passed = sinks[0].valid && sinks[1].valid &&
        sinks[0].init[0] == 1 && sinks[0].init[1] == 1 &&
        sinks[1].init[0] == 1 && sinks[1].init[1] == 1 &&
        sinks[0].steps[0] == 2 && sinks[0].steps[1] == 2 &&
        sinks[1].steps[0] == 2 && sinks[1].steps[1] == 1;

cleanup:
    if (found) found->pVTbl->Release(found);
    if (points) points->pVTbl->Release(points);
    if (container) container->pVTbl->Release(container);
    /* Уничтожаем генераторы с активными подписками. */
    for (i = 0; i < 2; ++i) {
        if (point[i]) point[i]->pVTbl->Release(point[i]);
        if (sources[i]) sources[i]->pVTbl->Release(sources[i]);
        if (gen[i]) gen[i]->pVTbl->Release(gen[i]);
    }
    if (bus) bus->pVTbl->Release(bus);
    passed = passed && sinks[0].m_cRef == 1 && sinks[1].m_cRef == 1;
    puts(passed ? "PASS: LFSR events" : "FAIL: LFSR events");
    return passed ? 0 : 1;
}
