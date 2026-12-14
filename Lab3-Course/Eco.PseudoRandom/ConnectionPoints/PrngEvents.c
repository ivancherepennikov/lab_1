/* Адаптация CROOT.c. Контейнер и рассылка событий LFSR. */
#include "PrngEvents.h"
#include "IEcoPseudoRandomEvents.h"
#include "CPrngEnumConnectionPoints.h"

static int16_t ECOCALLMETHOD ContainerQuery(IEcoConnectionPointContainer* me, const UGUID* iid, void** out) {
    IEcoUnknown* owner = ((PrngEvents*)me)->owner;
    return owner->pVTbl->QueryInterface(owner, iid, out);
}
static uint32_t ECOCALLMETHOD ContainerAddRef(IEcoConnectionPointContainer* me) {
    IEcoUnknown* owner = ((PrngEvents*)me)->owner;
    return owner->pVTbl->AddRef(owner);
}
static uint32_t ECOCALLMETHOD ContainerRelease(IEcoConnectionPointContainer* me) {
    IEcoUnknown* owner = ((PrngEvents*)me)->owner;
    return owner->pVTbl->Release(owner);
}
static int16_t ECOCALLMETHOD EnumPoints(IEcoConnectionPointContainer* me, IEcoEnumConnectionPointsPtr_t* out) {
    CPrngConnectionPoint* point;
    if (!me || !out) return ERR_ECO_POINTER;
    point = &((PrngEvents*)me)->point;
    return createCPrngEnumConnectionPoints(point->m_pIMem, (IEcoConnectionPoint*)point, out);
}
static int16_t ECOCALLMETHOD FindPoint(IEcoConnectionPointContainer* me, const UGUID* iid, IEcoConnectionPoint** out) {
    if (!out) return ERR_ECO_POINTER;
    *out = 0;
    if (!me || !iid) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(iid, &IID_IEcoPseudoRandomEvents)) return ERR_ECO_NOINTERFACE;
    ContainerAddRef(me);
    *out = (IEcoConnectionPoint*)&((PrngEvents*)me)->point;
    return ERR_ECO_SUCCESS;
}

static IEcoConnectionPointContainerVTbl containerTable = {
    ContainerQuery, ContainerAddRef, ContainerRelease, EnumPoints, FindPoint
};

void PrngEventsInit(PrngEvents* events, IEcoUnknown* owner, IEcoMemoryAllocator1* mem, IEcoSystem1* system) {
    events->container.pVTbl = &containerTable;
    events->owner = owner;
    initCPrngConnectionPoint(&events->point, system, mem, &events->container, &IID_IEcoPseudoRandomEvents);
}

/* Получаем снимок до изменения регистра. Без подписок память не нужна. */
int16_t PrngEventsPrepare(PrngEvents* events, IEcoEnumConnections** out) {
    IEcoList1* list = events->point.m_pSinkList;
    IEcoConnectionPoint* point = (IEcoConnectionPoint*)&events->point;
    *out = 0;
    if (!list || !list->pVTbl->Count(list)) return 0;
    return point->pVTbl->EnumConnections(point, out);
}

void PrngEventsFire(PrngEvents* events, IEcoEnumConnections* pEnum, int initialized,
                    uint64_t first, uint64_t second, uint16_t detail) {
    EcoConnectionData cd;
    IEcoUnknown* owner = events->owner;
    if (!pEnum) return;
    owner->pVTbl->AddRef(owner);
    while (pEnum->pVTbl->Next(pEnum, 1, &cd, 0) == 0) {
        /* Advise уже получил IEcoPseudoRandomEvents через QueryInterface. */
        IEcoPseudoRandomEvents* sink = (IEcoPseudoRandomEvents*)cd.pUnk;
        if (initialized) sink->pVTbl->OnInitialized(sink, owner, detail, first, second);
        else sink->pVTbl->OnStep(sink, owner, first, detail, second);
        sink->pVTbl->Release(sink);
    }
    pEnum->pVTbl->Release(pEnum);
    owner->pVTbl->Release(owner);
}
