//
// Generated file, do not edit! Created by nedtool 5.6 from mac/MacFrame.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include "MacFrame_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace {
template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)(static_cast<const omnetpp::cObject *>(t));
}

template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && !std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)dynamic_cast<const void *>(t);
}

template <class T> inline
typename std::enable_if<!std::is_polymorphic<T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)static_cast<const void *>(t);
}

}


// forward
template<typename T, typename A>
std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec);

// Template rule to generate operator<< for shared_ptr<T>
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const std::shared_ptr<T>& t) { return out << t.get(); }

// Template rule which fires if a struct or class doesn't have operator<<
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const T&) {return out;}

// operator<< for std::vector<T>
template<typename T, typename A>
inline std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec)
{
    out.put('{');
    for(typename std::vector<T,A>::const_iterator it = vec.begin(); it != vec.end(); ++it)
    {
        if (it != vec.begin()) {
            out.put(','); out.put(' ');
        }
        out << *it;
    }
    out.put('}');

    char buf[32];
    sprintf(buf, " (size=%u)", (unsigned int)vec.size());
    out.write(buf, strlen(buf));
    return out;
}

EXECUTE_ON_STARTUP(
    omnetpp::cEnum *e = omnetpp::cEnum::find("MacFrameType");
    if (!e) omnetpp::enums.getInstance()->add(e = new omnetpp::cEnum("MacFrameType"));
    e->insert(SAR, "SAR");
    e->insert(SAA, "SAA");
    e->insert(HELLO, "HELLO");
    e->insert(GAPSAR, "GAPSAR");
    e->insert(GAPSAA, "GAPSAA");
    e->insert(REPLY, "REPLY");
    e->insert(TC, "TC");
    e->insert(ICR, "ICR");
    e->insert(M_ADV, "M_ADV");
    e->insert(M_IN_ADV, "M_IN_ADV");
    e->insert(M_JOIN, "M_JOIN");
    e->insert(M_FOR_RELAY, "M_FOR_RELAY");
    e->insert(M_RELAY, "M_RELAY");
    e->insert(M_RREPLY, "M_RREPLY");
    e->insert(M_SCHEDULE, "M_SCHEDULE");
    e->insert(M_ADV_D, "M_ADV_D");
    e->insert(M_JOIN_D, "M_JOIN_D");
    e->insert(M_SCHEDULE_D, "M_SCHEDULE_D");
    e->insert(M_IN_ADV_D, "M_IN_ADV_D");
    e->insert(M_FOR_RELAY_D, "M_FOR_RELAY_D");
    e->insert(M_RELAY_D, "M_RELAY_D");
    e->insert(M_RREPLY_D, "M_RREPLY_D");
    e->insert(M_ADV_S, "M_ADV_S");
    e->insert(M_JOIN_S, "M_JOIN_S");
    e->insert(M_SCHEDULE_S, "M_SCHEDULE_S");
    e->insert(M_IN_ADV_S, "M_IN_ADV_S");
    e->insert(M_FOR_RELAY_S, "M_FOR_RELAY_S");
    e->insert(M_RELAY_S, "M_RELAY_S");
    e->insert(M_RREPLY_S, "M_RREPLY_S");
    e->insert(CN, "CN");
    e->insert(ICH, "ICH");
    e->insert(FRE, "FRE");
    e->insert(INTERFERE, "INTERFERE");
)

Register_Class(frameCtrl)

frameCtrl::frameCtrl() : ::inet::FieldsChunk()
{
}

frameCtrl::frameCtrl(const frameCtrl& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

frameCtrl::~frameCtrl()
{
}

frameCtrl& frameCtrl::operator=(const frameCtrl& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void frameCtrl::copy(const frameCtrl& other)
{
    this->fcLength = other.fcLength;
    this->fc_type = other.fc_type;
    this->src = other.src;
    this->dest = other.dest;
}

void frameCtrl::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->fcLength);
    doParsimPacking(b,this->fc_type);
    doParsimPacking(b,this->src);
    doParsimPacking(b,this->dest);
}

void frameCtrl::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->fcLength);
    doParsimUnpacking(b,this->fc_type);
    doParsimUnpacking(b,this->src);
    doParsimUnpacking(b,this->dest);
}

uint16_t frameCtrl::getFcLength() const
{
    return this->fcLength;
}

void frameCtrl::setFcLength(uint16_t fcLength)
{
    handleChange();
    this->fcLength = fcLength;
}

uint8_t frameCtrl::getFc_type() const
{
    return this->fc_type;
}

void frameCtrl::setFc_type(uint8_t fc_type)
{
    handleChange();
    this->fc_type = fc_type;
}

const inet::MacAddress& frameCtrl::getSrc() const
{
    return this->src;
}

void frameCtrl::setSrc(const inet::MacAddress& src)
{
    handleChange();
    this->src = src;
}

const inet::MacAddress& frameCtrl::getDest() const
{
    return this->dest;
}

void frameCtrl::setDest(const inet::MacAddress& dest)
{
    handleChange();
    this->dest = dest;
}

class frameCtrlDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_fcLength,
        FIELD_fc_type,
        FIELD_src,
        FIELD_dest,
    };
  public:
    frameCtrlDescriptor();
    virtual ~frameCtrlDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(frameCtrlDescriptor)

frameCtrlDescriptor::frameCtrlDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(frameCtrl)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

frameCtrlDescriptor::~frameCtrlDescriptor()
{
    delete[] propertynames;
}

bool frameCtrlDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<frameCtrl *>(obj)!=nullptr;
}

const char **frameCtrlDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *frameCtrlDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int frameCtrlDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int frameCtrlDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_fcLength
        FD_ISEDITABLE,    // FIELD_fc_type
        0,    // FIELD_src
        0,    // FIELD_dest
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *frameCtrlDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "fcLength",
        "fc_type",
        "src",
        "dest",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int frameCtrlDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'f' && strcmp(fieldName, "fcLength") == 0) return base+0;
    if (fieldName[0] == 'f' && strcmp(fieldName, "fc_type") == 0) return base+1;
    if (fieldName[0] == 's' && strcmp(fieldName, "src") == 0) return base+2;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dest") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *frameCtrlDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint16_t",    // FIELD_fcLength
        "uint8_t",    // FIELD_fc_type
        "inet::MacAddress",    // FIELD_src
        "inet::MacAddress",    // FIELD_dest
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **frameCtrlDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *frameCtrlDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int frameCtrlDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    frameCtrl *pp = (frameCtrl *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *frameCtrlDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    frameCtrl *pp = (frameCtrl *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string frameCtrlDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    frameCtrl *pp = (frameCtrl *)object; (void)pp;
    switch (field) {
        case FIELD_fcLength: return ulong2string(pp->getFcLength());
        case FIELD_fc_type: return ulong2string(pp->getFc_type());
        case FIELD_src: return pp->getSrc().str();
        case FIELD_dest: return pp->getDest().str();
        default: return "";
    }
}

bool frameCtrlDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    frameCtrl *pp = (frameCtrl *)object; (void)pp;
    switch (field) {
        case FIELD_fcLength: pp->setFcLength(string2ulong(value)); return true;
        case FIELD_fc_type: pp->setFc_type(string2ulong(value)); return true;
        default: return false;
    }
}

const char *frameCtrlDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *frameCtrlDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    frameCtrl *pp = (frameCtrl *)object; (void)pp;
    switch (field) {
        case FIELD_src: return toVoidPtr(&pp->getSrc()); break;
        case FIELD_dest: return toVoidPtr(&pp->getDest()); break;
        default: return nullptr;
    }
}

Register_Class(nodeStat)

nodeStat::nodeStat() : ::inet::FieldsChunk()
{
}

nodeStat::nodeStat(const nodeStat& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

nodeStat::~nodeStat()
{
}

nodeStat& nodeStat::operator=(const nodeStat& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void nodeStat::copy(const nodeStat& other)
{
    for (size_t i = 0; i < SLOTNUM; i++) {
        this->nsStatus[i] = other.nsStatus[i];
    }
}

void nodeStat::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimArrayPacking(b,this->nsStatus,SLOTNUM);
}

void nodeStat::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->nsStatus,SLOTNUM);
}

size_t nodeStat::getNsStatusArraySize() const
{
    return SLOTNUM;
}

uint8_t nodeStat::getNsStatus(size_t k) const
{
    if (k >= SLOTNUM) throw omnetpp::cRuntimeError("Array of size SLOTNUM indexed by %lu", (unsigned long)k);
    return this->nsStatus[k];
}

void nodeStat::setNsStatus(size_t k, uint8_t nsStatus)
{
    if (k >= SLOTNUM) throw omnetpp::cRuntimeError("Array of size SLOTNUM indexed by %lu", (unsigned long)k);
    handleChange();
    this->nsStatus[k] = nsStatus;
}

class nodeStatDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_nsStatus,
    };
  public:
    nodeStatDescriptor();
    virtual ~nodeStatDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(nodeStatDescriptor)

nodeStatDescriptor::nodeStatDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(nodeStat)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

nodeStatDescriptor::~nodeStatDescriptor()
{
    delete[] propertynames;
}

bool nodeStatDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<nodeStat *>(obj)!=nullptr;
}

const char **nodeStatDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *nodeStatDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int nodeStatDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int nodeStatDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_nsStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *nodeStatDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "nsStatus",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int nodeStatDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nsStatus") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *nodeStatDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_nsStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **nodeStatDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *nodeStatDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int nodeStatDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    nodeStat *pp = (nodeStat *)object; (void)pp;
    switch (field) {
        case FIELD_nsStatus: return SLOTNUM;
        default: return 0;
    }
}

const char *nodeStatDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeStat *pp = (nodeStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string nodeStatDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeStat *pp = (nodeStat *)object; (void)pp;
    switch (field) {
        case FIELD_nsStatus: return ulong2string(pp->getNsStatus(i));
        default: return "";
    }
}

bool nodeStatDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    nodeStat *pp = (nodeStat *)object; (void)pp;
    switch (field) {
        case FIELD_nsStatus: pp->setNsStatus(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *nodeStatDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *nodeStatDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    nodeStat *pp = (nodeStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(absLocinfo)

absLocinfo::absLocinfo() : ::inet::FieldsChunk()
{
}

absLocinfo::absLocinfo(const absLocinfo& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

absLocinfo::~absLocinfo()
{
}

absLocinfo& absLocinfo::operator=(const absLocinfo& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void absLocinfo::copy(const absLocinfo& other)
{
    this->absLongitude = other.absLongitude;
    this->absLatitude = other.absLatitude;
    this->absAltitude = other.absAltitude;
}

void absLocinfo::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->absLongitude);
    doParsimPacking(b,this->absLatitude);
    doParsimPacking(b,this->absAltitude);
}

void absLocinfo::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->absLongitude);
    doParsimUnpacking(b,this->absLatitude);
    doParsimUnpacking(b,this->absAltitude);
}

uint16_t absLocinfo::getAbsLongitude() const
{
    return this->absLongitude;
}

void absLocinfo::setAbsLongitude(uint16_t absLongitude)
{
    handleChange();
    this->absLongitude = absLongitude;
}

uint16_t absLocinfo::getAbsLatitude() const
{
    return this->absLatitude;
}

void absLocinfo::setAbsLatitude(uint16_t absLatitude)
{
    handleChange();
    this->absLatitude = absLatitude;
}

uint16_t absLocinfo::getAbsAltitude() const
{
    return this->absAltitude;
}

void absLocinfo::setAbsAltitude(uint16_t absAltitude)
{
    handleChange();
    this->absAltitude = absAltitude;
}

class absLocinfoDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_absLongitude,
        FIELD_absLatitude,
        FIELD_absAltitude,
    };
  public:
    absLocinfoDescriptor();
    virtual ~absLocinfoDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(absLocinfoDescriptor)

absLocinfoDescriptor::absLocinfoDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(absLocinfo)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

absLocinfoDescriptor::~absLocinfoDescriptor()
{
    delete[] propertynames;
}

bool absLocinfoDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<absLocinfo *>(obj)!=nullptr;
}

const char **absLocinfoDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *absLocinfoDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int absLocinfoDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int absLocinfoDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_absLongitude
        FD_ISEDITABLE,    // FIELD_absLatitude
        FD_ISEDITABLE,    // FIELD_absAltitude
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *absLocinfoDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "absLongitude",
        "absLatitude",
        "absAltitude",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int absLocinfoDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'a' && strcmp(fieldName, "absLongitude") == 0) return base+0;
    if (fieldName[0] == 'a' && strcmp(fieldName, "absLatitude") == 0) return base+1;
    if (fieldName[0] == 'a' && strcmp(fieldName, "absAltitude") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *absLocinfoDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint16_t",    // FIELD_absLongitude
        "uint16_t",    // FIELD_absLatitude
        "uint16_t",    // FIELD_absAltitude
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **absLocinfoDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *absLocinfoDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int absLocinfoDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    absLocinfo *pp = (absLocinfo *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *absLocinfoDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    absLocinfo *pp = (absLocinfo *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string absLocinfoDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    absLocinfo *pp = (absLocinfo *)object; (void)pp;
    switch (field) {
        case FIELD_absLongitude: return ulong2string(pp->getAbsLongitude());
        case FIELD_absLatitude: return ulong2string(pp->getAbsLatitude());
        case FIELD_absAltitude: return ulong2string(pp->getAbsAltitude());
        default: return "";
    }
}

bool absLocinfoDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    absLocinfo *pp = (absLocinfo *)object; (void)pp;
    switch (field) {
        case FIELD_absLongitude: pp->setAbsLongitude(string2ulong(value)); return true;
        case FIELD_absLatitude: pp->setAbsLatitude(string2ulong(value)); return true;
        case FIELD_absAltitude: pp->setAbsAltitude(string2ulong(value)); return true;
        default: return false;
    }
}

const char *absLocinfoDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *absLocinfoDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    absLocinfo *pp = (absLocinfo *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(reLocinfo)

reLocinfo::reLocinfo() : ::inet::FieldsChunk()
{
}

reLocinfo::reLocinfo(const reLocinfo& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

reLocinfo::~reLocinfo()
{
}

reLocinfo& reLocinfo::operator=(const reLocinfo& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void reLocinfo::copy(const reLocinfo& other)
{
    this->reDOA = other.reDOA;
    this->reserve = other.reserve;
}

void reLocinfo::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->reDOA);
    doParsimPacking(b,this->reserve);
}

void reLocinfo::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->reDOA);
    doParsimUnpacking(b,this->reserve);
}

uint16_t reLocinfo::getReDOA() const
{
    return this->reDOA;
}

void reLocinfo::setReDOA(uint16_t reDOA)
{
    handleChange();
    this->reDOA = reDOA;
}

uint8_t reLocinfo::getReserve() const
{
    return this->reserve;
}

void reLocinfo::setReserve(uint8_t reserve)
{
    handleChange();
    this->reserve = reserve;
}

class reLocinfoDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_reDOA,
        FIELD_reserve,
    };
  public:
    reLocinfoDescriptor();
    virtual ~reLocinfoDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(reLocinfoDescriptor)

reLocinfoDescriptor::reLocinfoDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(reLocinfo)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

reLocinfoDescriptor::~reLocinfoDescriptor()
{
    delete[] propertynames;
}

bool reLocinfoDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<reLocinfo *>(obj)!=nullptr;
}

const char **reLocinfoDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *reLocinfoDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int reLocinfoDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int reLocinfoDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_reDOA
        FD_ISEDITABLE,    // FIELD_reserve
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *reLocinfoDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "reDOA",
        "reserve",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int reLocinfoDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "reDOA") == 0) return base+0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "reserve") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *reLocinfoDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint16_t",    // FIELD_reDOA
        "uint8_t",    // FIELD_reserve
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **reLocinfoDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *reLocinfoDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int reLocinfoDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    reLocinfo *pp = (reLocinfo *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *reLocinfoDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    reLocinfo *pp = (reLocinfo *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string reLocinfoDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    reLocinfo *pp = (reLocinfo *)object; (void)pp;
    switch (field) {
        case FIELD_reDOA: return ulong2string(pp->getReDOA());
        case FIELD_reserve: return ulong2string(pp->getReserve());
        default: return "";
    }
}

bool reLocinfoDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    reLocinfo *pp = (reLocinfo *)object; (void)pp;
    switch (field) {
        case FIELD_reDOA: pp->setReDOA(string2ulong(value)); return true;
        case FIELD_reserve: pp->setReserve(string2ulong(value)); return true;
        default: return false;
    }
}

const char *reLocinfoDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *reLocinfoDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    reLocinfo *pp = (reLocinfo *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(SARFrame)

SARFrame::SARFrame() : ::frameCtrl()
{
}

SARFrame::SARFrame(const SARFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

SARFrame::~SARFrame()
{
}

SARFrame& SARFrame::operator=(const SARFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void SARFrame::copy(const SARFrame& other)
{
    this->SARNodeStat = other.SARNodeStat;
    this->SARSlotRequestNum = other.SARSlotRequestNum;
    this->SARNeighNum = other.SARNeighNum;
    this->SARGPSFlag = other.SARGPSFlag;
    this->SARAbsLocation = other.SARAbsLocation;
    this->SARReLocation = other.SARReLocation;
}

void SARFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->SARNodeStat);
    doParsimPacking(b,this->SARSlotRequestNum);
    doParsimPacking(b,this->SARNeighNum);
    doParsimPacking(b,this->SARGPSFlag);
    doParsimPacking(b,this->SARAbsLocation);
    doParsimPacking(b,this->SARReLocation);
}

void SARFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->SARNodeStat);
    doParsimUnpacking(b,this->SARSlotRequestNum);
    doParsimUnpacking(b,this->SARNeighNum);
    doParsimUnpacking(b,this->SARGPSFlag);
    doParsimUnpacking(b,this->SARAbsLocation);
    doParsimUnpacking(b,this->SARReLocation);
}

const nodeStat& SARFrame::getSARNodeStat() const
{
    return this->SARNodeStat;
}

void SARFrame::setSARNodeStat(const nodeStat& SARNodeStat)
{
    handleChange();
    this->SARNodeStat = SARNodeStat;
}

uint8_t SARFrame::getSARSlotRequestNum() const
{
    return this->SARSlotRequestNum;
}

void SARFrame::setSARSlotRequestNum(uint8_t SARSlotRequestNum)
{
    handleChange();
    this->SARSlotRequestNum = SARSlotRequestNum;
}

uint8_t SARFrame::getSARNeighNum() const
{
    return this->SARNeighNum;
}

void SARFrame::setSARNeighNum(uint8_t SARNeighNum)
{
    handleChange();
    this->SARNeighNum = SARNeighNum;
}

uint8_t SARFrame::getSARGPSFlag() const
{
    return this->SARGPSFlag;
}

void SARFrame::setSARGPSFlag(uint8_t SARGPSFlag)
{
    handleChange();
    this->SARGPSFlag = SARGPSFlag;
}

const absLocinfo& SARFrame::getSARAbsLocation() const
{
    return this->SARAbsLocation;
}

void SARFrame::setSARAbsLocation(const absLocinfo& SARAbsLocation)
{
    handleChange();
    this->SARAbsLocation = SARAbsLocation;
}

const reLocinfo& SARFrame::getSARReLocation() const
{
    return this->SARReLocation;
}

void SARFrame::setSARReLocation(const reLocinfo& SARReLocation)
{
    handleChange();
    this->SARReLocation = SARReLocation;
}

class SARFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_SARNodeStat,
        FIELD_SARSlotRequestNum,
        FIELD_SARNeighNum,
        FIELD_SARGPSFlag,
        FIELD_SARAbsLocation,
        FIELD_SARReLocation,
    };
  public:
    SARFrameDescriptor();
    virtual ~SARFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(SARFrameDescriptor)

SARFrameDescriptor::SARFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(SARFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

SARFrameDescriptor::~SARFrameDescriptor()
{
    delete[] propertynames;
}

bool SARFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<SARFrame *>(obj)!=nullptr;
}

const char **SARFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *SARFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int SARFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 6+basedesc->getFieldCount() : 6;
}

unsigned int SARFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SARNodeStat
        FD_ISEDITABLE,    // FIELD_SARSlotRequestNum
        FD_ISEDITABLE,    // FIELD_SARNeighNum
        FD_ISEDITABLE,    // FIELD_SARGPSFlag
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SARAbsLocation
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SARReLocation
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *SARFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "SARNodeStat",
        "SARSlotRequestNum",
        "SARNeighNum",
        "SARGPSFlag",
        "SARAbsLocation",
        "SARReLocation",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int SARFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARNodeStat") == 0) return base+0;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARSlotRequestNum") == 0) return base+1;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARNeighNum") == 0) return base+2;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARGPSFlag") == 0) return base+3;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARAbsLocation") == 0) return base+4;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SARReLocation") == 0) return base+5;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *SARFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "nodeStat",    // FIELD_SARNodeStat
        "uint8_t",    // FIELD_SARSlotRequestNum
        "uint8_t",    // FIELD_SARNeighNum
        "uint8_t",    // FIELD_SARGPSFlag
        "absLocinfo",    // FIELD_SARAbsLocation
        "reLocinfo",    // FIELD_SARReLocation
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **SARFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *SARFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int SARFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    SARFrame *pp = (SARFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *SARFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    SARFrame *pp = (SARFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string SARFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    SARFrame *pp = (SARFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SARNodeStat: {std::stringstream out; out << pp->getSARNodeStat(); return out.str();}
        case FIELD_SARSlotRequestNum: return ulong2string(pp->getSARSlotRequestNum());
        case FIELD_SARNeighNum: return ulong2string(pp->getSARNeighNum());
        case FIELD_SARGPSFlag: return ulong2string(pp->getSARGPSFlag());
        case FIELD_SARAbsLocation: {std::stringstream out; out << pp->getSARAbsLocation(); return out.str();}
        case FIELD_SARReLocation: {std::stringstream out; out << pp->getSARReLocation(); return out.str();}
        default: return "";
    }
}

bool SARFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    SARFrame *pp = (SARFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SARSlotRequestNum: pp->setSARSlotRequestNum(string2ulong(value)); return true;
        case FIELD_SARNeighNum: pp->setSARNeighNum(string2ulong(value)); return true;
        case FIELD_SARGPSFlag: pp->setSARGPSFlag(string2ulong(value)); return true;
        default: return false;
    }
}

const char *SARFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_SARNodeStat: return omnetpp::opp_typename(typeid(nodeStat));
        case FIELD_SARAbsLocation: return omnetpp::opp_typename(typeid(absLocinfo));
        case FIELD_SARReLocation: return omnetpp::opp_typename(typeid(reLocinfo));
        default: return nullptr;
    };
}

void *SARFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    SARFrame *pp = (SARFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SARNodeStat: return toVoidPtr(&pp->getSARNodeStat()); break;
        case FIELD_SARAbsLocation: return toVoidPtr(&pp->getSARAbsLocation()); break;
        case FIELD_SARReLocation: return toVoidPtr(&pp->getSARReLocation()); break;
        default: return nullptr;
    }
}

Register_Class(nodeAssignedStat)

nodeAssignedStat::nodeAssignedStat() : ::inet::FieldsChunk()
{
}

nodeAssignedStat::nodeAssignedStat(const nodeAssignedStat& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

nodeAssignedStat::~nodeAssignedStat()
{
}

nodeAssignedStat& nodeAssignedStat::operator=(const nodeAssignedStat& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void nodeAssignedStat::copy(const nodeAssignedStat& other)
{
    for (size_t i = 0; i < SLOTNUM; i++) {
        this->naStatus[i] = other.naStatus[i];
    }
}

void nodeAssignedStat::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimArrayPacking(b,this->naStatus,SLOTNUM);
}

void nodeAssignedStat::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->naStatus,SLOTNUM);
}

size_t nodeAssignedStat::getNaStatusArraySize() const
{
    return SLOTNUM;
}

uint8_t nodeAssignedStat::getNaStatus(size_t k) const
{
    if (k >= SLOTNUM) throw omnetpp::cRuntimeError("Array of size SLOTNUM indexed by %lu", (unsigned long)k);
    return this->naStatus[k];
}

void nodeAssignedStat::setNaStatus(size_t k, uint8_t naStatus)
{
    if (k >= SLOTNUM) throw omnetpp::cRuntimeError("Array of size SLOTNUM indexed by %lu", (unsigned long)k);
    handleChange();
    this->naStatus[k] = naStatus;
}

class nodeAssignedStatDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_naStatus,
    };
  public:
    nodeAssignedStatDescriptor();
    virtual ~nodeAssignedStatDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(nodeAssignedStatDescriptor)

nodeAssignedStatDescriptor::nodeAssignedStatDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(nodeAssignedStat)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

nodeAssignedStatDescriptor::~nodeAssignedStatDescriptor()
{
    delete[] propertynames;
}

bool nodeAssignedStatDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<nodeAssignedStat *>(obj)!=nullptr;
}

const char **nodeAssignedStatDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *nodeAssignedStatDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int nodeAssignedStatDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int nodeAssignedStatDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_naStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *nodeAssignedStatDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "naStatus",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int nodeAssignedStatDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "naStatus") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *nodeAssignedStatDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_naStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **nodeAssignedStatDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *nodeAssignedStatDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int nodeAssignedStatDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    nodeAssignedStat *pp = (nodeAssignedStat *)object; (void)pp;
    switch (field) {
        case FIELD_naStatus: return SLOTNUM;
        default: return 0;
    }
}

const char *nodeAssignedStatDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeAssignedStat *pp = (nodeAssignedStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string nodeAssignedStatDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeAssignedStat *pp = (nodeAssignedStat *)object; (void)pp;
    switch (field) {
        case FIELD_naStatus: return ulong2string(pp->getNaStatus(i));
        default: return "";
    }
}

bool nodeAssignedStatDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    nodeAssignedStat *pp = (nodeAssignedStat *)object; (void)pp;
    switch (field) {
        case FIELD_naStatus: pp->setNaStatus(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *nodeAssignedStatDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *nodeAssignedStatDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    nodeAssignedStat *pp = (nodeAssignedStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(nodeOrderStat)

nodeOrderStat::nodeOrderStat() : ::inet::FieldsChunk()
{
}

nodeOrderStat::nodeOrderStat(const nodeOrderStat& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

nodeOrderStat::~nodeOrderStat()
{
}

nodeOrderStat& nodeOrderStat::operator=(const nodeOrderStat& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void nodeOrderStat::copy(const nodeOrderStat& other)
{
    for (size_t i = 0; i < NEIGHNUM; i++) {
        this->noStatus[i] = other.noStatus[i];
    }
}

void nodeOrderStat::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimArrayPacking(b,this->noStatus,NEIGHNUM);
}

void nodeOrderStat::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->noStatus,NEIGHNUM);
}

size_t nodeOrderStat::getNoStatusArraySize() const
{
    return NEIGHNUM;
}

uint8_t nodeOrderStat::getNoStatus(size_t k) const
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    return this->noStatus[k];
}

void nodeOrderStat::setNoStatus(size_t k, uint8_t noStatus)
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    handleChange();
    this->noStatus[k] = noStatus;
}

class nodeOrderStatDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_noStatus,
    };
  public:
    nodeOrderStatDescriptor();
    virtual ~nodeOrderStatDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(nodeOrderStatDescriptor)

nodeOrderStatDescriptor::nodeOrderStatDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(nodeOrderStat)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

nodeOrderStatDescriptor::~nodeOrderStatDescriptor()
{
    delete[] propertynames;
}

bool nodeOrderStatDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<nodeOrderStat *>(obj)!=nullptr;
}

const char **nodeOrderStatDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *nodeOrderStatDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int nodeOrderStatDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int nodeOrderStatDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_noStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *nodeOrderStatDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "noStatus",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int nodeOrderStatDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "noStatus") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *nodeOrderStatDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_noStatus
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **nodeOrderStatDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *nodeOrderStatDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int nodeOrderStatDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    nodeOrderStat *pp = (nodeOrderStat *)object; (void)pp;
    switch (field) {
        case FIELD_noStatus: return NEIGHNUM;
        default: return 0;
    }
}

const char *nodeOrderStatDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeOrderStat *pp = (nodeOrderStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string nodeOrderStatDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    nodeOrderStat *pp = (nodeOrderStat *)object; (void)pp;
    switch (field) {
        case FIELD_noStatus: return ulong2string(pp->getNoStatus(i));
        default: return "";
    }
}

bool nodeOrderStatDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    nodeOrderStat *pp = (nodeOrderStat *)object; (void)pp;
    switch (field) {
        case FIELD_noStatus: pp->setNoStatus(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *nodeOrderStatDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *nodeOrderStatDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    nodeOrderStat *pp = (nodeOrderStat *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(angleIndic)

angleIndic::angleIndic() : ::inet::FieldsChunk()
{
}

angleIndic::angleIndic(const angleIndic& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

angleIndic::~angleIndic()
{
}

angleIndic& angleIndic::operator=(const angleIndic& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void angleIndic::copy(const angleIndic& other)
{
    for (size_t i = 0; i < 28; i++) {
        this->angleIndication[i] = other.angleIndication[i];
    }
}

void angleIndic::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimArrayPacking(b,this->angleIndication,28);
}

void angleIndic::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->angleIndication,28);
}

size_t angleIndic::getAngleIndicationArraySize() const
{
    return 28;
}

uint8_t angleIndic::getAngleIndication(size_t k) const
{
    if (k >= 28) throw omnetpp::cRuntimeError("Array of size 28 indexed by %lu", (unsigned long)k);
    return this->angleIndication[k];
}

void angleIndic::setAngleIndication(size_t k, uint8_t angleIndication)
{
    if (k >= 28) throw omnetpp::cRuntimeError("Array of size 28 indexed by %lu", (unsigned long)k);
    handleChange();
    this->angleIndication[k] = angleIndication;
}

class angleIndicDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_angleIndication,
    };
  public:
    angleIndicDescriptor();
    virtual ~angleIndicDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(angleIndicDescriptor)

angleIndicDescriptor::angleIndicDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(angleIndic)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

angleIndicDescriptor::~angleIndicDescriptor()
{
    delete[] propertynames;
}

bool angleIndicDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<angleIndic *>(obj)!=nullptr;
}

const char **angleIndicDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *angleIndicDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int angleIndicDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int angleIndicDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_angleIndication
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *angleIndicDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "angleIndication",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int angleIndicDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'a' && strcmp(fieldName, "angleIndication") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *angleIndicDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_angleIndication
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **angleIndicDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *angleIndicDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int angleIndicDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    angleIndic *pp = (angleIndic *)object; (void)pp;
    switch (field) {
        case FIELD_angleIndication: return 28;
        default: return 0;
    }
}

const char *angleIndicDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    angleIndic *pp = (angleIndic *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string angleIndicDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    angleIndic *pp = (angleIndic *)object; (void)pp;
    switch (field) {
        case FIELD_angleIndication: return ulong2string(pp->getAngleIndication(i));
        default: return "";
    }
}

bool angleIndicDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    angleIndic *pp = (angleIndic *)object; (void)pp;
    switch (field) {
        case FIELD_angleIndication: pp->setAngleIndication(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *angleIndicDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *angleIndicDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    angleIndic *pp = (angleIndic *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(SAAFrame)

SAAFrame::SAAFrame() : ::frameCtrl()
{
}

SAAFrame::SAAFrame(const SAAFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

SAAFrame::~SAAFrame()
{
}

SAAFrame& SAAFrame::operator=(const SAAFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void SAAFrame::copy(const SAAFrame& other)
{
    this->SAANaStatus = other.SAANaStatus;
    this->SAANoStatus = other.SAANoStatus;
    this->SAAAngleIndic = other.SAAAngleIndic;
    this->SAAValidFlag = other.SAAValidFlag;
    this->SAAHopCount = other.SAAHopCount;
    this->SAACurrentSource = other.SAACurrentSource;
    this->SAANextAddress = other.SAANextAddress;
}

void SAAFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->SAANaStatus);
    doParsimPacking(b,this->SAANoStatus);
    doParsimPacking(b,this->SAAAngleIndic);
    doParsimPacking(b,this->SAAValidFlag);
    doParsimPacking(b,this->SAAHopCount);
    doParsimPacking(b,this->SAACurrentSource);
    doParsimPacking(b,this->SAANextAddress);
}

void SAAFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->SAANaStatus);
    doParsimUnpacking(b,this->SAANoStatus);
    doParsimUnpacking(b,this->SAAAngleIndic);
    doParsimUnpacking(b,this->SAAValidFlag);
    doParsimUnpacking(b,this->SAAHopCount);
    doParsimUnpacking(b,this->SAACurrentSource);
    doParsimUnpacking(b,this->SAANextAddress);
}

const nodeAssignedStat& SAAFrame::getSAANaStatus() const
{
    return this->SAANaStatus;
}

void SAAFrame::setSAANaStatus(const nodeAssignedStat& SAANaStatus)
{
    handleChange();
    this->SAANaStatus = SAANaStatus;
}

const nodeOrderStat& SAAFrame::getSAANoStatus() const
{
    return this->SAANoStatus;
}

void SAAFrame::setSAANoStatus(const nodeOrderStat& SAANoStatus)
{
    handleChange();
    this->SAANoStatus = SAANoStatus;
}

const angleIndic& SAAFrame::getSAAAngleIndic() const
{
    return this->SAAAngleIndic;
}

void SAAFrame::setSAAAngleIndic(const angleIndic& SAAAngleIndic)
{
    handleChange();
    this->SAAAngleIndic = SAAAngleIndic;
}

uint8_t SAAFrame::getSAAValidFlag() const
{
    return this->SAAValidFlag;
}

void SAAFrame::setSAAValidFlag(uint8_t SAAValidFlag)
{
    handleChange();
    this->SAAValidFlag = SAAValidFlag;
}

uint8_t SAAFrame::getSAAHopCount() const
{
    return this->SAAHopCount;
}

void SAAFrame::setSAAHopCount(uint8_t SAAHopCount)
{
    handleChange();
    this->SAAHopCount = SAAHopCount;
}

const inet::MacAddress& SAAFrame::getSAACurrentSource() const
{
    return this->SAACurrentSource;
}

void SAAFrame::setSAACurrentSource(const inet::MacAddress& SAACurrentSource)
{
    handleChange();
    this->SAACurrentSource = SAACurrentSource;
}

const inet::MacAddress& SAAFrame::getSAANextAddress() const
{
    return this->SAANextAddress;
}

void SAAFrame::setSAANextAddress(const inet::MacAddress& SAANextAddress)
{
    handleChange();
    this->SAANextAddress = SAANextAddress;
}

class SAAFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_SAANaStatus,
        FIELD_SAANoStatus,
        FIELD_SAAAngleIndic,
        FIELD_SAAValidFlag,
        FIELD_SAAHopCount,
        FIELD_SAACurrentSource,
        FIELD_SAANextAddress,
    };
  public:
    SAAFrameDescriptor();
    virtual ~SAAFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(SAAFrameDescriptor)

SAAFrameDescriptor::SAAFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(SAAFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

SAAFrameDescriptor::~SAAFrameDescriptor()
{
    delete[] propertynames;
}

bool SAAFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<SAAFrame *>(obj)!=nullptr;
}

const char **SAAFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *SAAFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int SAAFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 7+basedesc->getFieldCount() : 7;
}

unsigned int SAAFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SAANaStatus
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SAANoStatus
        FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_SAAAngleIndic
        FD_ISEDITABLE,    // FIELD_SAAValidFlag
        FD_ISEDITABLE,    // FIELD_SAAHopCount
        0,    // FIELD_SAACurrentSource
        0,    // FIELD_SAANextAddress
    };
    return (field >= 0 && field < 7) ? fieldTypeFlags[field] : 0;
}

const char *SAAFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "SAANaStatus",
        "SAANoStatus",
        "SAAAngleIndic",
        "SAAValidFlag",
        "SAAHopCount",
        "SAACurrentSource",
        "SAANextAddress",
    };
    return (field >= 0 && field < 7) ? fieldNames[field] : nullptr;
}

int SAAFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAANaStatus") == 0) return base+0;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAANoStatus") == 0) return base+1;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAAAngleIndic") == 0) return base+2;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAAValidFlag") == 0) return base+3;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAAHopCount") == 0) return base+4;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAACurrentSource") == 0) return base+5;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SAANextAddress") == 0) return base+6;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *SAAFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "nodeAssignedStat",    // FIELD_SAANaStatus
        "nodeOrderStat",    // FIELD_SAANoStatus
        "angleIndic",    // FIELD_SAAAngleIndic
        "uint8_t",    // FIELD_SAAValidFlag
        "uint8_t",    // FIELD_SAAHopCount
        "inet::MacAddress",    // FIELD_SAACurrentSource
        "inet::MacAddress",    // FIELD_SAANextAddress
    };
    return (field >= 0 && field < 7) ? fieldTypeStrings[field] : nullptr;
}

const char **SAAFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *SAAFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int SAAFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    SAAFrame *pp = (SAAFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *SAAFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    SAAFrame *pp = (SAAFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string SAAFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    SAAFrame *pp = (SAAFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SAANaStatus: {std::stringstream out; out << pp->getSAANaStatus(); return out.str();}
        case FIELD_SAANoStatus: {std::stringstream out; out << pp->getSAANoStatus(); return out.str();}
        case FIELD_SAAAngleIndic: {std::stringstream out; out << pp->getSAAAngleIndic(); return out.str();}
        case FIELD_SAAValidFlag: return ulong2string(pp->getSAAValidFlag());
        case FIELD_SAAHopCount: return ulong2string(pp->getSAAHopCount());
        case FIELD_SAACurrentSource: return pp->getSAACurrentSource().str();
        case FIELD_SAANextAddress: return pp->getSAANextAddress().str();
        default: return "";
    }
}

bool SAAFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    SAAFrame *pp = (SAAFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SAAValidFlag: pp->setSAAValidFlag(string2ulong(value)); return true;
        case FIELD_SAAHopCount: pp->setSAAHopCount(string2ulong(value)); return true;
        default: return false;
    }
}

const char *SAAFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_SAANaStatus: return omnetpp::opp_typename(typeid(nodeAssignedStat));
        case FIELD_SAANoStatus: return omnetpp::opp_typename(typeid(nodeOrderStat));
        case FIELD_SAAAngleIndic: return omnetpp::opp_typename(typeid(angleIndic));
        default: return nullptr;
    };
}

void *SAAFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    SAAFrame *pp = (SAAFrame *)object; (void)pp;
    switch (field) {
        case FIELD_SAANaStatus: return toVoidPtr(&pp->getSAANaStatus()); break;
        case FIELD_SAANoStatus: return toVoidPtr(&pp->getSAANoStatus()); break;
        case FIELD_SAAAngleIndic: return toVoidPtr(&pp->getSAAAngleIndic()); break;
        case FIELD_SAACurrentSource: return toVoidPtr(&pp->getSAACurrentSource()); break;
        case FIELD_SAANextAddress: return toVoidPtr(&pp->getSAANextAddress()); break;
        default: return nullptr;
    }
}

Register_Class(HELLOFrame)

HELLOFrame::HELLOFrame() : ::frameCtrl()
{
}

HELLOFrame::HELLOFrame(const HELLOFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

HELLOFrame::~HELLOFrame()
{
}

HELLOFrame& HELLOFrame::operator=(const HELLOFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void HELLOFrame::copy(const HELLOFrame& other)
{
    this->HELLOSrc = other.HELLOSrc;
    this->HELLOId = other.HELLOId;
    this->HELLOTTL = other.HELLOTTL;
    this->Load = other.Load;
    this->Energy = other.Energy;
}

void HELLOFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->HELLOSrc);
    doParsimPacking(b,this->HELLOId);
    doParsimPacking(b,this->HELLOTTL);
    doParsimPacking(b,this->Load);
    doParsimPacking(b,this->Energy);
}

void HELLOFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->HELLOSrc);
    doParsimUnpacking(b,this->HELLOId);
    doParsimUnpacking(b,this->HELLOTTL);
    doParsimUnpacking(b,this->Load);
    doParsimUnpacking(b,this->Energy);
}

const inet::MacAddress& HELLOFrame::getHELLOSrc() const
{
    return this->HELLOSrc;
}

void HELLOFrame::setHELLOSrc(const inet::MacAddress& HELLOSrc)
{
    handleChange();
    this->HELLOSrc = HELLOSrc;
}

uint16_t HELLOFrame::getHELLOId() const
{
    return this->HELLOId;
}

void HELLOFrame::setHELLOId(uint16_t HELLOId)
{
    handleChange();
    this->HELLOId = HELLOId;
}

uint16_t HELLOFrame::getHELLOTTL() const
{
    return this->HELLOTTL;
}

void HELLOFrame::setHELLOTTL(uint16_t HELLOTTL)
{
    handleChange();
    this->HELLOTTL = HELLOTTL;
}

uint8_t HELLOFrame::getLoad() const
{
    return this->Load;
}

void HELLOFrame::setLoad(uint8_t Load)
{
    handleChange();
    this->Load = Load;
}

uint16_t HELLOFrame::getEnergy() const
{
    return this->Energy;
}

void HELLOFrame::setEnergy(uint16_t Energy)
{
    handleChange();
    this->Energy = Energy;
}

class HELLOFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_HELLOSrc,
        FIELD_HELLOId,
        FIELD_HELLOTTL,
        FIELD_Load,
        FIELD_Energy,
    };
  public:
    HELLOFrameDescriptor();
    virtual ~HELLOFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(HELLOFrameDescriptor)

HELLOFrameDescriptor::HELLOFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(HELLOFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

HELLOFrameDescriptor::~HELLOFrameDescriptor()
{
    delete[] propertynames;
}

bool HELLOFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<HELLOFrame *>(obj)!=nullptr;
}

const char **HELLOFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *HELLOFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int HELLOFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int HELLOFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        0,    // FIELD_HELLOSrc
        FD_ISEDITABLE,    // FIELD_HELLOId
        FD_ISEDITABLE,    // FIELD_HELLOTTL
        FD_ISEDITABLE,    // FIELD_Load
        FD_ISEDITABLE,    // FIELD_Energy
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *HELLOFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "HELLOSrc",
        "HELLOId",
        "HELLOTTL",
        "Load",
        "Energy",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int HELLOFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'H' && strcmp(fieldName, "HELLOSrc") == 0) return base+0;
    if (fieldName[0] == 'H' && strcmp(fieldName, "HELLOId") == 0) return base+1;
    if (fieldName[0] == 'H' && strcmp(fieldName, "HELLOTTL") == 0) return base+2;
    if (fieldName[0] == 'L' && strcmp(fieldName, "Load") == 0) return base+3;
    if (fieldName[0] == 'E' && strcmp(fieldName, "Energy") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *HELLOFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::MacAddress",    // FIELD_HELLOSrc
        "uint16_t",    // FIELD_HELLOId
        "uint16_t",    // FIELD_HELLOTTL
        "uint8_t",    // FIELD_Load
        "uint16_t",    // FIELD_Energy
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **HELLOFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *HELLOFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int HELLOFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    HELLOFrame *pp = (HELLOFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *HELLOFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    HELLOFrame *pp = (HELLOFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string HELLOFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    HELLOFrame *pp = (HELLOFrame *)object; (void)pp;
    switch (field) {
        case FIELD_HELLOSrc: return pp->getHELLOSrc().str();
        case FIELD_HELLOId: return ulong2string(pp->getHELLOId());
        case FIELD_HELLOTTL: return ulong2string(pp->getHELLOTTL());
        case FIELD_Load: return ulong2string(pp->getLoad());
        case FIELD_Energy: return ulong2string(pp->getEnergy());
        default: return "";
    }
}

bool HELLOFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    HELLOFrame *pp = (HELLOFrame *)object; (void)pp;
    switch (field) {
        case FIELD_HELLOId: pp->setHELLOId(string2ulong(value)); return true;
        case FIELD_HELLOTTL: pp->setHELLOTTL(string2ulong(value)); return true;
        case FIELD_Load: pp->setLoad(string2ulong(value)); return true;
        case FIELD_Energy: pp->setEnergy(string2ulong(value)); return true;
        default: return false;
    }
}

const char *HELLOFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *HELLOFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    HELLOFrame *pp = (HELLOFrame *)object; (void)pp;
    switch (field) {
        case FIELD_HELLOSrc: return toVoidPtr(&pp->getHELLOSrc()); break;
        default: return nullptr;
    }
}

Register_Class(NodeBlock)

NodeBlock::NodeBlock() : ::inet::FieldsChunk()
{
}

NodeBlock::NodeBlock(const NodeBlock& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

NodeBlock::~NodeBlock()
{
}

NodeBlock& NodeBlock::operator=(const NodeBlock& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void NodeBlock::copy(const NodeBlock& other)
{
    this->RE_CanNbID = other.RE_CanNbID;
    this->RE_CanNbSNR = other.RE_CanNbSNR;
}

void NodeBlock::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->RE_CanNbID);
    doParsimPacking(b,this->RE_CanNbSNR);
}

void NodeBlock::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->RE_CanNbID);
    doParsimUnpacking(b,this->RE_CanNbSNR);
}

uint8_t NodeBlock::getRE_CanNbID() const
{
    return this->RE_CanNbID;
}

void NodeBlock::setRE_CanNbID(uint8_t RE_CanNbID)
{
    handleChange();
    this->RE_CanNbID = RE_CanNbID;
}

uint8_t NodeBlock::getRE_CanNbSNR() const
{
    return this->RE_CanNbSNR;
}

void NodeBlock::setRE_CanNbSNR(uint8_t RE_CanNbSNR)
{
    handleChange();
    this->RE_CanNbSNR = RE_CanNbSNR;
}

class NodeBlockDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_RE_CanNbID,
        FIELD_RE_CanNbSNR,
    };
  public:
    NodeBlockDescriptor();
    virtual ~NodeBlockDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(NodeBlockDescriptor)

NodeBlockDescriptor::NodeBlockDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(NodeBlock)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

NodeBlockDescriptor::~NodeBlockDescriptor()
{
    delete[] propertynames;
}

bool NodeBlockDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<NodeBlock *>(obj)!=nullptr;
}

const char **NodeBlockDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *NodeBlockDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int NodeBlockDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int NodeBlockDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_RE_CanNbID
        FD_ISEDITABLE,    // FIELD_RE_CanNbSNR
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *NodeBlockDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "RE_CanNbID",
        "RE_CanNbSNR",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int NodeBlockDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_CanNbID") == 0) return base+0;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_CanNbSNR") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *NodeBlockDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_RE_CanNbID
        "uint8_t",    // FIELD_RE_CanNbSNR
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **NodeBlockDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *NodeBlockDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int NodeBlockDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    NodeBlock *pp = (NodeBlock *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *NodeBlockDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    NodeBlock *pp = (NodeBlock *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string NodeBlockDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    NodeBlock *pp = (NodeBlock *)object; (void)pp;
    switch (field) {
        case FIELD_RE_CanNbID: return ulong2string(pp->getRE_CanNbID());
        case FIELD_RE_CanNbSNR: return ulong2string(pp->getRE_CanNbSNR());
        default: return "";
    }
}

bool NodeBlockDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    NodeBlock *pp = (NodeBlock *)object; (void)pp;
    switch (field) {
        case FIELD_RE_CanNbID: pp->setRE_CanNbID(string2ulong(value)); return true;
        case FIELD_RE_CanNbSNR: pp->setRE_CanNbSNR(string2ulong(value)); return true;
        default: return false;
    }
}

const char *NodeBlockDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *NodeBlockDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    NodeBlock *pp = (NodeBlock *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(REPLYFrame)

REPLYFrame::REPLYFrame() : ::frameCtrl()
{
}

REPLYFrame::REPLYFrame(const REPLYFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

REPLYFrame::~REPLYFrame()
{
}

REPLYFrame& REPLYFrame::operator=(const REPLYFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void REPLYFrame::copy(const REPLYFrame& other)
{
    this->RE_ID = other.RE_ID;
    this->RE_Load = other.RE_Load;
    this->cnbCnt = other.cnbCnt;
    for (size_t i = 0; i < 16; i++) {
        this->cnb[i] = other.cnb[i];
    }
    this->RE_CanNbCnt = other.RE_CanNbCnt;
    for (size_t i = 0; i < NEIGHNUM; i++) {
        this->RE_NB[i] = other.RE_NB[i];
    }
}

void REPLYFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->RE_ID);
    doParsimPacking(b,this->RE_Load);
    doParsimPacking(b,this->cnbCnt);
    doParsimArrayPacking(b,this->cnb,16);
    doParsimPacking(b,this->RE_CanNbCnt);
    doParsimArrayPacking(b,this->RE_NB,NEIGHNUM);
}

void REPLYFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->RE_ID);
    doParsimUnpacking(b,this->RE_Load);
    doParsimUnpacking(b,this->cnbCnt);
    doParsimArrayUnpacking(b,this->cnb,16);
    doParsimUnpacking(b,this->RE_CanNbCnt);
    doParsimArrayUnpacking(b,this->RE_NB,NEIGHNUM);
}

uint8_t REPLYFrame::getRE_ID() const
{
    return this->RE_ID;
}

void REPLYFrame::setRE_ID(uint8_t RE_ID)
{
    handleChange();
    this->RE_ID = RE_ID;
}

uint8_t REPLYFrame::getRE_Load() const
{
    return this->RE_Load;
}

void REPLYFrame::setRE_Load(uint8_t RE_Load)
{
    handleChange();
    this->RE_Load = RE_Load;
}

uint8_t REPLYFrame::getCnbCnt() const
{
    return this->cnbCnt;
}

void REPLYFrame::setCnbCnt(uint8_t cnbCnt)
{
    handleChange();
    this->cnbCnt = cnbCnt;
}

size_t REPLYFrame::getCnbArraySize() const
{
    return 16;
}

uint8_t REPLYFrame::getCnb(size_t k) const
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    return this->cnb[k];
}

void REPLYFrame::setCnb(size_t k, uint8_t cnb)
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    handleChange();
    this->cnb[k] = cnb;
}

uint8_t REPLYFrame::getRE_CanNbCnt() const
{
    return this->RE_CanNbCnt;
}

void REPLYFrame::setRE_CanNbCnt(uint8_t RE_CanNbCnt)
{
    handleChange();
    this->RE_CanNbCnt = RE_CanNbCnt;
}

size_t REPLYFrame::getRE_NBArraySize() const
{
    return NEIGHNUM;
}

const NodeBlock& REPLYFrame::getRE_NB(size_t k) const
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    return this->RE_NB[k];
}

void REPLYFrame::setRE_NB(size_t k, const NodeBlock& RE_NB)
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    handleChange();
    this->RE_NB[k] = RE_NB;
}

class REPLYFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_RE_ID,
        FIELD_RE_Load,
        FIELD_cnbCnt,
        FIELD_cnb,
        FIELD_RE_CanNbCnt,
        FIELD_RE_NB,
    };
  public:
    REPLYFrameDescriptor();
    virtual ~REPLYFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(REPLYFrameDescriptor)

REPLYFrameDescriptor::REPLYFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(REPLYFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

REPLYFrameDescriptor::~REPLYFrameDescriptor()
{
    delete[] propertynames;
}

bool REPLYFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<REPLYFrame *>(obj)!=nullptr;
}

const char **REPLYFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *REPLYFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int REPLYFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 6+basedesc->getFieldCount() : 6;
}

unsigned int REPLYFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_RE_ID
        FD_ISEDITABLE,    // FIELD_RE_Load
        FD_ISEDITABLE,    // FIELD_cnbCnt
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_cnb
        FD_ISEDITABLE,    // FIELD_RE_CanNbCnt
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_RE_NB
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *REPLYFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "RE_ID",
        "RE_Load",
        "cnbCnt",
        "cnb",
        "RE_CanNbCnt",
        "RE_NB",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int REPLYFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_ID") == 0) return base+0;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_Load") == 0) return base+1;
    if (fieldName[0] == 'c' && strcmp(fieldName, "cnbCnt") == 0) return base+2;
    if (fieldName[0] == 'c' && strcmp(fieldName, "cnb") == 0) return base+3;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_CanNbCnt") == 0) return base+4;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RE_NB") == 0) return base+5;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *REPLYFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_RE_ID
        "uint8_t",    // FIELD_RE_Load
        "uint8_t",    // FIELD_cnbCnt
        "uint8_t",    // FIELD_cnb
        "uint8_t",    // FIELD_RE_CanNbCnt
        "NodeBlock",    // FIELD_RE_NB
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **REPLYFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *REPLYFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int REPLYFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    REPLYFrame *pp = (REPLYFrame *)object; (void)pp;
    switch (field) {
        case FIELD_cnb: return 16;
        case FIELD_RE_NB: return NEIGHNUM;
        default: return 0;
    }
}

const char *REPLYFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    REPLYFrame *pp = (REPLYFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string REPLYFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    REPLYFrame *pp = (REPLYFrame *)object; (void)pp;
    switch (field) {
        case FIELD_RE_ID: return ulong2string(pp->getRE_ID());
        case FIELD_RE_Load: return ulong2string(pp->getRE_Load());
        case FIELD_cnbCnt: return ulong2string(pp->getCnbCnt());
        case FIELD_cnb: return ulong2string(pp->getCnb(i));
        case FIELD_RE_CanNbCnt: return ulong2string(pp->getRE_CanNbCnt());
        case FIELD_RE_NB: {std::stringstream out; out << pp->getRE_NB(i); return out.str();}
        default: return "";
    }
}

bool REPLYFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    REPLYFrame *pp = (REPLYFrame *)object; (void)pp;
    switch (field) {
        case FIELD_RE_ID: pp->setRE_ID(string2ulong(value)); return true;
        case FIELD_RE_Load: pp->setRE_Load(string2ulong(value)); return true;
        case FIELD_cnbCnt: pp->setCnbCnt(string2ulong(value)); return true;
        case FIELD_cnb: pp->setCnb(i,string2ulong(value)); return true;
        case FIELD_RE_CanNbCnt: pp->setRE_CanNbCnt(string2ulong(value)); return true;
        default: return false;
    }
}

const char *REPLYFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_RE_NB: return omnetpp::opp_typename(typeid(NodeBlock));
        default: return nullptr;
    };
}

void *REPLYFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    REPLYFrame *pp = (REPLYFrame *)object; (void)pp;
    switch (field) {
        case FIELD_RE_NB: return toVoidPtr(&pp->getRE_NB(i)); break;
        default: return nullptr;
    }
}

Register_Class(TC_NB)

TC_NB::TC_NB() : ::inet::FieldsChunk()
{
}

TC_NB::TC_NB(const TC_NB& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

TC_NB::~TC_NB()
{
}

TC_NB& TC_NB::operator=(const TC_NB& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void TC_NB::copy(const TC_NB& other)
{
    this->Nb_ID = other.Nb_ID;
    this->NB_Load = other.NB_Load;
    this->createTime = other.createTime;
    this->isValid = other.isValid;
    this->SNR = other.SNR;
    this->TC_Seq = other.TC_Seq;
    this->energy = other.energy;
}

void TC_NB::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->Nb_ID);
    doParsimPacking(b,this->NB_Load);
    doParsimPacking(b,this->createTime);
    doParsimPacking(b,this->isValid);
    doParsimPacking(b,this->SNR);
    doParsimPacking(b,this->TC_Seq);
    doParsimPacking(b,this->energy);
}

void TC_NB::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->Nb_ID);
    doParsimUnpacking(b,this->NB_Load);
    doParsimUnpacking(b,this->createTime);
    doParsimUnpacking(b,this->isValid);
    doParsimUnpacking(b,this->SNR);
    doParsimUnpacking(b,this->TC_Seq);
    doParsimUnpacking(b,this->energy);
}

uint8_t TC_NB::getNb_ID() const
{
    return this->Nb_ID;
}

void TC_NB::setNb_ID(uint8_t Nb_ID)
{
    handleChange();
    this->Nb_ID = Nb_ID;
}

uint8_t TC_NB::getNB_Load() const
{
    return this->NB_Load;
}

void TC_NB::setNB_Load(uint8_t NB_Load)
{
    handleChange();
    this->NB_Load = NB_Load;
}

uint8_t TC_NB::getCreateTime() const
{
    return this->createTime;
}

void TC_NB::setCreateTime(uint8_t createTime)
{
    handleChange();
    this->createTime = createTime;
}

uint8_t TC_NB::getIsValid() const
{
    return this->isValid;
}

void TC_NB::setIsValid(uint8_t isValid)
{
    handleChange();
    this->isValid = isValid;
}

uint16_t TC_NB::getSNR() const
{
    return this->SNR;
}

void TC_NB::setSNR(uint16_t SNR)
{
    handleChange();
    this->SNR = SNR;
}

uint16_t TC_NB::getTC_Seq() const
{
    return this->TC_Seq;
}

void TC_NB::setTC_Seq(uint16_t TC_Seq)
{
    handleChange();
    this->TC_Seq = TC_Seq;
}

uint16_t TC_NB::getEnergy() const
{
    return this->energy;
}

void TC_NB::setEnergy(uint16_t energy)
{
    handleChange();
    this->energy = energy;
}

class TC_NBDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_Nb_ID,
        FIELD_NB_Load,
        FIELD_createTime,
        FIELD_isValid,
        FIELD_SNR,
        FIELD_TC_Seq,
        FIELD_energy,
    };
  public:
    TC_NBDescriptor();
    virtual ~TC_NBDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(TC_NBDescriptor)

TC_NBDescriptor::TC_NBDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(TC_NB)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

TC_NBDescriptor::~TC_NBDescriptor()
{
    delete[] propertynames;
}

bool TC_NBDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TC_NB *>(obj)!=nullptr;
}

const char **TC_NBDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *TC_NBDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int TC_NBDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 7+basedesc->getFieldCount() : 7;
}

unsigned int TC_NBDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_Nb_ID
        FD_ISEDITABLE,    // FIELD_NB_Load
        FD_ISEDITABLE,    // FIELD_createTime
        FD_ISEDITABLE,    // FIELD_isValid
        FD_ISEDITABLE,    // FIELD_SNR
        FD_ISEDITABLE,    // FIELD_TC_Seq
        FD_ISEDITABLE,    // FIELD_energy
    };
    return (field >= 0 && field < 7) ? fieldTypeFlags[field] : 0;
}

const char *TC_NBDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "Nb_ID",
        "NB_Load",
        "createTime",
        "isValid",
        "SNR",
        "TC_Seq",
        "energy",
    };
    return (field >= 0 && field < 7) ? fieldNames[field] : nullptr;
}

int TC_NBDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'N' && strcmp(fieldName, "Nb_ID") == 0) return base+0;
    if (fieldName[0] == 'N' && strcmp(fieldName, "NB_Load") == 0) return base+1;
    if (fieldName[0] == 'c' && strcmp(fieldName, "createTime") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "isValid") == 0) return base+3;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SNR") == 0) return base+4;
    if (fieldName[0] == 'T' && strcmp(fieldName, "TC_Seq") == 0) return base+5;
    if (fieldName[0] == 'e' && strcmp(fieldName, "energy") == 0) return base+6;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *TC_NBDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_Nb_ID
        "uint8_t",    // FIELD_NB_Load
        "uint8_t",    // FIELD_createTime
        "uint8_t",    // FIELD_isValid
        "uint16_t",    // FIELD_SNR
        "uint16_t",    // FIELD_TC_Seq
        "uint16_t",    // FIELD_energy
    };
    return (field >= 0 && field < 7) ? fieldTypeStrings[field] : nullptr;
}

const char **TC_NBDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *TC_NBDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int TC_NBDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    TC_NB *pp = (TC_NB *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *TC_NBDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TC_NB *pp = (TC_NB *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TC_NBDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TC_NB *pp = (TC_NB *)object; (void)pp;
    switch (field) {
        case FIELD_Nb_ID: return ulong2string(pp->getNb_ID());
        case FIELD_NB_Load: return ulong2string(pp->getNB_Load());
        case FIELD_createTime: return ulong2string(pp->getCreateTime());
        case FIELD_isValid: return ulong2string(pp->getIsValid());
        case FIELD_SNR: return ulong2string(pp->getSNR());
        case FIELD_TC_Seq: return ulong2string(pp->getTC_Seq());
        case FIELD_energy: return ulong2string(pp->getEnergy());
        default: return "";
    }
}

bool TC_NBDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    TC_NB *pp = (TC_NB *)object; (void)pp;
    switch (field) {
        case FIELD_Nb_ID: pp->setNb_ID(string2ulong(value)); return true;
        case FIELD_NB_Load: pp->setNB_Load(string2ulong(value)); return true;
        case FIELD_createTime: pp->setCreateTime(string2ulong(value)); return true;
        case FIELD_isValid: pp->setIsValid(string2ulong(value)); return true;
        case FIELD_SNR: pp->setSNR(string2ulong(value)); return true;
        case FIELD_TC_Seq: pp->setTC_Seq(string2ulong(value)); return true;
        case FIELD_energy: pp->setEnergy(string2ulong(value)); return true;
        default: return false;
    }
}

const char *TC_NBDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *TC_NBDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    TC_NB *pp = (TC_NB *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(TC_Block)

TC_Block::TC_Block() : ::inet::FieldsChunk()
{
}

TC_Block::TC_Block(const TC_Block& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

TC_Block::~TC_Block()
{
}

TC_Block& TC_Block::operator=(const TC_Block& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void TC_Block::copy(const TC_Block& other)
{
    this->TCBlock_Seq = other.TCBlock_Seq;
    this->Original_ID = other.Original_ID;
    this->Nb_Cnt = other.Nb_Cnt;
    for (size_t i = 0; i < NEIGHNUM; i++) {
        this->NB_BL[i] = other.NB_BL[i];
    }
}

void TC_Block::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->TCBlock_Seq);
    doParsimPacking(b,this->Original_ID);
    doParsimPacking(b,this->Nb_Cnt);
    doParsimArrayPacking(b,this->NB_BL,NEIGHNUM);
}

void TC_Block::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->TCBlock_Seq);
    doParsimUnpacking(b,this->Original_ID);
    doParsimUnpacking(b,this->Nb_Cnt);
    doParsimArrayUnpacking(b,this->NB_BL,NEIGHNUM);
}

uint16_t TC_Block::getTCBlock_Seq() const
{
    return this->TCBlock_Seq;
}

void TC_Block::setTCBlock_Seq(uint16_t TCBlock_Seq)
{
    handleChange();
    this->TCBlock_Seq = TCBlock_Seq;
}

uint8_t TC_Block::getOriginal_ID() const
{
    return this->Original_ID;
}

void TC_Block::setOriginal_ID(uint8_t Original_ID)
{
    handleChange();
    this->Original_ID = Original_ID;
}

uint8_t TC_Block::getNb_Cnt() const
{
    return this->Nb_Cnt;
}

void TC_Block::setNb_Cnt(uint8_t Nb_Cnt)
{
    handleChange();
    this->Nb_Cnt = Nb_Cnt;
}

size_t TC_Block::getNB_BLArraySize() const
{
    return NEIGHNUM;
}

const TC_NB& TC_Block::getNB_BL(size_t k) const
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    return this->NB_BL[k];
}

void TC_Block::setNB_BL(size_t k, const TC_NB& NB_BL)
{
    if (k >= NEIGHNUM) throw omnetpp::cRuntimeError("Array of size NEIGHNUM indexed by %lu", (unsigned long)k);
    handleChange();
    this->NB_BL[k] = NB_BL;
}

class TC_BlockDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_TCBlock_Seq,
        FIELD_Original_ID,
        FIELD_Nb_Cnt,
        FIELD_NB_BL,
    };
  public:
    TC_BlockDescriptor();
    virtual ~TC_BlockDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(TC_BlockDescriptor)

TC_BlockDescriptor::TC_BlockDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(TC_Block)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

TC_BlockDescriptor::~TC_BlockDescriptor()
{
    delete[] propertynames;
}

bool TC_BlockDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TC_Block *>(obj)!=nullptr;
}

const char **TC_BlockDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *TC_BlockDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int TC_BlockDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int TC_BlockDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_TCBlock_Seq
        FD_ISEDITABLE,    // FIELD_Original_ID
        FD_ISEDITABLE,    // FIELD_Nb_Cnt
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_NB_BL
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *TC_BlockDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "TCBlock_Seq",
        "Original_ID",
        "Nb_Cnt",
        "NB_BL",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int TC_BlockDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'T' && strcmp(fieldName, "TCBlock_Seq") == 0) return base+0;
    if (fieldName[0] == 'O' && strcmp(fieldName, "Original_ID") == 0) return base+1;
    if (fieldName[0] == 'N' && strcmp(fieldName, "Nb_Cnt") == 0) return base+2;
    if (fieldName[0] == 'N' && strcmp(fieldName, "NB_BL") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *TC_BlockDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint16_t",    // FIELD_TCBlock_Seq
        "uint8_t",    // FIELD_Original_ID
        "uint8_t",    // FIELD_Nb_Cnt
        "TC_NB",    // FIELD_NB_BL
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **TC_BlockDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *TC_BlockDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int TC_BlockDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    TC_Block *pp = (TC_Block *)object; (void)pp;
    switch (field) {
        case FIELD_NB_BL: return NEIGHNUM;
        default: return 0;
    }
}

const char *TC_BlockDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TC_Block *pp = (TC_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TC_BlockDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TC_Block *pp = (TC_Block *)object; (void)pp;
    switch (field) {
        case FIELD_TCBlock_Seq: return ulong2string(pp->getTCBlock_Seq());
        case FIELD_Original_ID: return ulong2string(pp->getOriginal_ID());
        case FIELD_Nb_Cnt: return ulong2string(pp->getNb_Cnt());
        case FIELD_NB_BL: {std::stringstream out; out << pp->getNB_BL(i); return out.str();}
        default: return "";
    }
}

bool TC_BlockDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    TC_Block *pp = (TC_Block *)object; (void)pp;
    switch (field) {
        case FIELD_TCBlock_Seq: pp->setTCBlock_Seq(string2ulong(value)); return true;
        case FIELD_Original_ID: pp->setOriginal_ID(string2ulong(value)); return true;
        case FIELD_Nb_Cnt: pp->setNb_Cnt(string2ulong(value)); return true;
        default: return false;
    }
}

const char *TC_BlockDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_NB_BL: return omnetpp::opp_typename(typeid(TC_NB));
        default: return nullptr;
    };
}

void *TC_BlockDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    TC_Block *pp = (TC_Block *)object; (void)pp;
    switch (field) {
        case FIELD_NB_BL: return toVoidPtr(&pp->getNB_BL(i)); break;
        default: return nullptr;
    }
}

Register_Class(TCFrame)

TCFrame::TCFrame() : ::frameCtrl()
{
}

TCFrame::TCFrame(const TCFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

TCFrame::~TCFrame()
{
}

TCFrame& TCFrame::operator=(const TCFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void TCFrame::copy(const TCFrame& other)
{
    for (size_t i = 0; i < 8; i++) {
        this->TCB[i] = other.TCB[i];
    }
}

void TCFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimArrayPacking(b,this->TCB,8);
}

void TCFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->TCB,8);
}

size_t TCFrame::getTCBArraySize() const
{
    return 8;
}

const TC_Block& TCFrame::getTCB(size_t k) const
{
    if (k >= 8) throw omnetpp::cRuntimeError("Array of size 8 indexed by %lu", (unsigned long)k);
    return this->TCB[k];
}

void TCFrame::setTCB(size_t k, const TC_Block& TCB)
{
    if (k >= 8) throw omnetpp::cRuntimeError("Array of size 8 indexed by %lu", (unsigned long)k);
    handleChange();
    this->TCB[k] = TCB;
}

class TCFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_TCB,
    };
  public:
    TCFrameDescriptor();
    virtual ~TCFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(TCFrameDescriptor)

TCFrameDescriptor::TCFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(TCFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

TCFrameDescriptor::~TCFrameDescriptor()
{
    delete[] propertynames;
}

bool TCFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TCFrame *>(obj)!=nullptr;
}

const char **TCFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *TCFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int TCFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int TCFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_TCB
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *TCFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "TCB",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int TCFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'T' && strcmp(fieldName, "TCB") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *TCFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "TC_Block",    // FIELD_TCB
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **TCFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *TCFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int TCFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    TCFrame *pp = (TCFrame *)object; (void)pp;
    switch (field) {
        case FIELD_TCB: return 8;
        default: return 0;
    }
}

const char *TCFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TCFrame *pp = (TCFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TCFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    TCFrame *pp = (TCFrame *)object; (void)pp;
    switch (field) {
        case FIELD_TCB: {std::stringstream out; out << pp->getTCB(i); return out.str();}
        default: return "";
    }
}

bool TCFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    TCFrame *pp = (TCFrame *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *TCFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_TCB: return omnetpp::opp_typename(typeid(TC_Block));
        default: return nullptr;
    };
}

void *TCFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    TCFrame *pp = (TCFrame *)object; (void)pp;
    switch (field) {
        case FIELD_TCB: return toVoidPtr(&pp->getTCB(i)); break;
        default: return nullptr;
    }
}

Register_Class(ICRFrame)

ICRFrame::ICRFrame() : ::frameCtrl()
{
}

ICRFrame::ICRFrame(const ICRFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

ICRFrame::~ICRFrame()
{
}

ICRFrame& ICRFrame::operator=(const ICRFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void ICRFrame::copy(const ICRFrame& other)
{
    for (size_t i = 0; i < 12; i++) {
        this->nodeID[i] = other.nodeID[i];
    }
    for (size_t i = 0; i < 4; i++) {
        this->reserve[i] = other.reserve[i];
    }
}

void ICRFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimArrayPacking(b,this->nodeID,12);
    doParsimArrayPacking(b,this->reserve,4);
}

void ICRFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->nodeID,12);
    doParsimArrayUnpacking(b,this->reserve,4);
}

size_t ICRFrame::getNodeIDArraySize() const
{
    return 12;
}

uint8_t ICRFrame::getNodeID(size_t k) const
{
    if (k >= 12) throw omnetpp::cRuntimeError("Array of size 12 indexed by %lu", (unsigned long)k);
    return this->nodeID[k];
}

void ICRFrame::setNodeID(size_t k, uint8_t nodeID)
{
    if (k >= 12) throw omnetpp::cRuntimeError("Array of size 12 indexed by %lu", (unsigned long)k);
    handleChange();
    this->nodeID[k] = nodeID;
}

size_t ICRFrame::getReserveArraySize() const
{
    return 4;
}

uint8_t ICRFrame::getReserve(size_t k) const
{
    if (k >= 4) throw omnetpp::cRuntimeError("Array of size 4 indexed by %lu", (unsigned long)k);
    return this->reserve[k];
}

void ICRFrame::setReserve(size_t k, uint8_t reserve)
{
    if (k >= 4) throw omnetpp::cRuntimeError("Array of size 4 indexed by %lu", (unsigned long)k);
    handleChange();
    this->reserve[k] = reserve;
}

class ICRFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_nodeID,
        FIELD_reserve,
    };
  public:
    ICRFrameDescriptor();
    virtual ~ICRFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(ICRFrameDescriptor)

ICRFrameDescriptor::ICRFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(ICRFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

ICRFrameDescriptor::~ICRFrameDescriptor()
{
    delete[] propertynames;
}

bool ICRFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<ICRFrame *>(obj)!=nullptr;
}

const char **ICRFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *ICRFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int ICRFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int ICRFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_nodeID
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_reserve
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *ICRFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "nodeID",
        "reserve",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int ICRFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeID") == 0) return base+0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "reserve") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *ICRFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_nodeID
        "uint8_t",    // FIELD_reserve
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **ICRFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *ICRFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int ICRFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    ICRFrame *pp = (ICRFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeID: return 12;
        case FIELD_reserve: return 4;
        default: return 0;
    }
}

const char *ICRFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICRFrame *pp = (ICRFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string ICRFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICRFrame *pp = (ICRFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeID: return ulong2string(pp->getNodeID(i));
        case FIELD_reserve: return ulong2string(pp->getReserve(i));
        default: return "";
    }
}

bool ICRFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    ICRFrame *pp = (ICRFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeID: pp->setNodeID(i,string2ulong(value)); return true;
        case FIELD_reserve: pp->setReserve(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *ICRFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *ICRFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    ICRFrame *pp = (ICRFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(gapSARFrame)

gapSARFrame::gapSARFrame() : ::SARFrame()
{
}

gapSARFrame::gapSARFrame(const gapSARFrame& other) : ::SARFrame(other)
{
    copy(other);
}

gapSARFrame::~gapSARFrame()
{
}

gapSARFrame& gapSARFrame::operator=(const gapSARFrame& other)
{
    if (this == &other) return *this;
    ::SARFrame::operator=(other);
    copy(other);
    return *this;
}

void gapSARFrame::copy(const gapSARFrame& other)
{
    this->fireCtrlSignal = other.fireCtrlSignal;
}

void gapSARFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::SARFrame::parsimPack(b);
    doParsimPacking(b,this->fireCtrlSignal);
}

void gapSARFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::SARFrame::parsimUnpack(b);
    doParsimUnpacking(b,this->fireCtrlSignal);
}

uint8_t gapSARFrame::getFireCtrlSignal() const
{
    return this->fireCtrlSignal;
}

void gapSARFrame::setFireCtrlSignal(uint8_t fireCtrlSignal)
{
    handleChange();
    this->fireCtrlSignal = fireCtrlSignal;
}

class gapSARFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_fireCtrlSignal,
    };
  public:
    gapSARFrameDescriptor();
    virtual ~gapSARFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(gapSARFrameDescriptor)

gapSARFrameDescriptor::gapSARFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(gapSARFrame)), "SARFrame")
{
    propertynames = nullptr;
}

gapSARFrameDescriptor::~gapSARFrameDescriptor()
{
    delete[] propertynames;
}

bool gapSARFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<gapSARFrame *>(obj)!=nullptr;
}

const char **gapSARFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *gapSARFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int gapSARFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int gapSARFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_fireCtrlSignal
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *gapSARFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "fireCtrlSignal",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int gapSARFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'f' && strcmp(fieldName, "fireCtrlSignal") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *gapSARFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_fireCtrlSignal
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **gapSARFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *gapSARFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int gapSARFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    gapSARFrame *pp = (gapSARFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *gapSARFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    gapSARFrame *pp = (gapSARFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string gapSARFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    gapSARFrame *pp = (gapSARFrame *)object; (void)pp;
    switch (field) {
        case FIELD_fireCtrlSignal: return ulong2string(pp->getFireCtrlSignal());
        default: return "";
    }
}

bool gapSARFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    gapSARFrame *pp = (gapSARFrame *)object; (void)pp;
    switch (field) {
        case FIELD_fireCtrlSignal: pp->setFireCtrlSignal(string2ulong(value)); return true;
        default: return false;
    }
}

const char *gapSARFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *gapSARFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    gapSARFrame *pp = (gapSARFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(gapSAAFrame)

gapSAAFrame::gapSAAFrame() : ::SAAFrame()
{
}

gapSAAFrame::gapSAAFrame(const gapSAAFrame& other) : ::SAAFrame(other)
{
    copy(other);
}

gapSAAFrame::~gapSAAFrame()
{
}

gapSAAFrame& gapSAAFrame::operator=(const gapSAAFrame& other)
{
    if (this == &other) return *this;
    ::SAAFrame::operator=(other);
    copy(other);
    return *this;
}

void gapSAAFrame::copy(const gapSAAFrame& other)
{
    this->fireCtrlSignal = other.fireCtrlSignal;
}

void gapSAAFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::SAAFrame::parsimPack(b);
    doParsimPacking(b,this->fireCtrlSignal);
}

void gapSAAFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::SAAFrame::parsimUnpack(b);
    doParsimUnpacking(b,this->fireCtrlSignal);
}

uint8_t gapSAAFrame::getFireCtrlSignal() const
{
    return this->fireCtrlSignal;
}

void gapSAAFrame::setFireCtrlSignal(uint8_t fireCtrlSignal)
{
    handleChange();
    this->fireCtrlSignal = fireCtrlSignal;
}

class gapSAAFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_fireCtrlSignal,
    };
  public:
    gapSAAFrameDescriptor();
    virtual ~gapSAAFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(gapSAAFrameDescriptor)

gapSAAFrameDescriptor::gapSAAFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(gapSAAFrame)), "SAAFrame")
{
    propertynames = nullptr;
}

gapSAAFrameDescriptor::~gapSAAFrameDescriptor()
{
    delete[] propertynames;
}

bool gapSAAFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<gapSAAFrame *>(obj)!=nullptr;
}

const char **gapSAAFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *gapSAAFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int gapSAAFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int gapSAAFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_fireCtrlSignal
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *gapSAAFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "fireCtrlSignal",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int gapSAAFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'f' && strcmp(fieldName, "fireCtrlSignal") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *gapSAAFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_fireCtrlSignal
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **gapSAAFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *gapSAAFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int gapSAAFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    gapSAAFrame *pp = (gapSAAFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *gapSAAFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    gapSAAFrame *pp = (gapSAAFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string gapSAAFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    gapSAAFrame *pp = (gapSAAFrame *)object; (void)pp;
    switch (field) {
        case FIELD_fireCtrlSignal: return ulong2string(pp->getFireCtrlSignal());
        default: return "";
    }
}

bool gapSAAFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    gapSAAFrame *pp = (gapSAAFrame *)object; (void)pp;
    switch (field) {
        case FIELD_fireCtrlSignal: pp->setFireCtrlSignal(string2ulong(value)); return true;
        default: return false;
    }
}

const char *gapSAAFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *gapSAAFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    gapSAAFrame *pp = (gapSAAFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mAdvClause)

mAdvClause::mAdvClause() : ::inet::FieldsChunk()
{
}

mAdvClause::mAdvClause(const mAdvClause& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

mAdvClause::~mAdvClause()
{
}

mAdvClause& mAdvClause::operator=(const mAdvClause& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void mAdvClause::copy(const mAdvClause& other)
{
    this->dist = other.dist;
}

void mAdvClause::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->dist);
}

void mAdvClause::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->dist);
}

uint16_t mAdvClause::getDist() const
{
    return this->dist;
}

void mAdvClause::setDist(uint16_t dist)
{
    handleChange();
    this->dist = dist;
}

class mAdvClauseDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_dist,
    };
  public:
    mAdvClauseDescriptor();
    virtual ~mAdvClauseDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mAdvClauseDescriptor)

mAdvClauseDescriptor::mAdvClauseDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mAdvClause)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

mAdvClauseDescriptor::~mAdvClauseDescriptor()
{
    delete[] propertynames;
}

bool mAdvClauseDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mAdvClause *>(obj)!=nullptr;
}

const char **mAdvClauseDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mAdvClauseDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mAdvClauseDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int mAdvClauseDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_dist
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *mAdvClauseDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "dist",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int mAdvClauseDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dist") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mAdvClauseDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint16_t",    // FIELD_dist
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **mAdvClauseDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mAdvClauseDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mAdvClauseDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mAdvClause *pp = (mAdvClause *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mAdvClauseDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvClause *pp = (mAdvClause *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mAdvClauseDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvClause *pp = (mAdvClause *)object; (void)pp;
    switch (field) {
        case FIELD_dist: return ulong2string(pp->getDist());
        default: return "";
    }
}

bool mAdvClauseDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mAdvClause *pp = (mAdvClause *)object; (void)pp;
    switch (field) {
        case FIELD_dist: pp->setDist(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mAdvClauseDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mAdvClauseDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mAdvClause *pp = (mAdvClause *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mAdvFrame)

mAdvFrame::mAdvFrame() : ::frameCtrl()
{
}

mAdvFrame::mAdvFrame(const mAdvFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mAdvFrame::~mAdvFrame()
{
    delete [] this->mAdvContent;
}

mAdvFrame& mAdvFrame::operator=(const mAdvFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mAdvFrame::copy(const mAdvFrame& other)
{
    this->CH_ID = other.CH_ID;
    delete [] this->mAdvContent;
    this->mAdvContent = (other.mAdvContent_arraysize==0) ? nullptr : new mAdvClause[other.mAdvContent_arraysize];
    mAdvContent_arraysize = other.mAdvContent_arraysize;
    for (size_t i = 0; i < mAdvContent_arraysize; i++) {
        this->mAdvContent[i] = other.mAdvContent[i];
    }
}

void mAdvFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->CH_ID);
    b->pack(mAdvContent_arraysize);
    doParsimArrayPacking(b,this->mAdvContent,mAdvContent_arraysize);
}

void mAdvFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->CH_ID);
    delete [] this->mAdvContent;
    b->unpack(mAdvContent_arraysize);
    if (mAdvContent_arraysize == 0) {
        this->mAdvContent = nullptr;
    } else {
        this->mAdvContent = new mAdvClause[mAdvContent_arraysize];
        doParsimArrayUnpacking(b,this->mAdvContent,mAdvContent_arraysize);
    }
}

uint8_t mAdvFrame::getCH_ID() const
{
    return this->CH_ID;
}

void mAdvFrame::setCH_ID(uint8_t CH_ID)
{
    handleChange();
    this->CH_ID = CH_ID;
}

size_t mAdvFrame::getMAdvContentArraySize() const
{
    return mAdvContent_arraysize;
}

const mAdvClause& mAdvFrame::getMAdvContent(size_t k) const
{
    if (k >= mAdvContent_arraysize) throw omnetpp::cRuntimeError("Array of size mAdvContent_arraysize indexed by %lu", (unsigned long)k);
    return this->mAdvContent[k];
}

void mAdvFrame::setContentSize(size_t newSize)
{
    handleChange();
    mAdvClause *mAdvContent2 = (newSize==0) ? nullptr : new mAdvClause[newSize];
    size_t minSize = mAdvContent_arraysize < newSize ? mAdvContent_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        mAdvContent2[i] = this->mAdvContent[i];
    delete [] this->mAdvContent;
    this->mAdvContent = mAdvContent2;
    mAdvContent_arraysize = newSize;
}

void mAdvFrame::setMAdvContent(size_t k, const mAdvClause& mAdvContent)
{
    if (k >= mAdvContent_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    this->mAdvContent[k] = mAdvContent;
}

void mAdvFrame::insertMAdvContent(size_t k, const mAdvClause& mAdvContent)
{
    handleChange();
    if (k > mAdvContent_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    size_t newSize = mAdvContent_arraysize + 1;
    mAdvClause *mAdvContent2 = new mAdvClause[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        mAdvContent2[i] = this->mAdvContent[i];
    mAdvContent2[k] = mAdvContent;
    for (i = k + 1; i < newSize; i++)
        mAdvContent2[i] = this->mAdvContent[i-1];
    delete [] this->mAdvContent;
    this->mAdvContent = mAdvContent2;
    mAdvContent_arraysize = newSize;
}

void mAdvFrame::insertMAdvContent(const mAdvClause& mAdvContent)
{
    insertMAdvContent(mAdvContent_arraysize, mAdvContent);
}

void mAdvFrame::eraseMAdvContent(size_t k)
{
    if (k >= mAdvContent_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    size_t newSize = mAdvContent_arraysize - 1;
    mAdvClause *mAdvContent2 = (newSize == 0) ? nullptr : new mAdvClause[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        mAdvContent2[i] = this->mAdvContent[i];
    for (i = k; i < newSize; i++)
        mAdvContent2[i] = this->mAdvContent[i+1];
    delete [] this->mAdvContent;
    this->mAdvContent = mAdvContent2;
    mAdvContent_arraysize = newSize;
}

class mAdvFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_CH_ID,
        FIELD_mAdvContent,
    };
  public:
    mAdvFrameDescriptor();
    virtual ~mAdvFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mAdvFrameDescriptor)

mAdvFrameDescriptor::mAdvFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mAdvFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mAdvFrameDescriptor::~mAdvFrameDescriptor()
{
    delete[] propertynames;
}

bool mAdvFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mAdvFrame *>(obj)!=nullptr;
}

const char **mAdvFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mAdvFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mAdvFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int mAdvFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_CH_ID
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_mAdvContent
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *mAdvFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "CH_ID",
        "mAdvContent",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int mAdvFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CH_ID") == 0) return base+0;
    if (fieldName[0] == 'm' && strcmp(fieldName, "mAdvContent") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mAdvFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_CH_ID
        "mAdvClause",    // FIELD_mAdvContent
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **mAdvFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_mAdvContent: {
            static const char *names[] = { "sizeSetter",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *mAdvFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_mAdvContent:
            if (!strcmp(propertyname, "sizeSetter")) return "setContentSize";
            return nullptr;
        default: return nullptr;
    }
}

int mAdvFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mAdvFrame *pp = (mAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_mAdvContent: return pp->getMAdvContentArraySize();
        default: return 0;
    }
}

const char *mAdvFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvFrame *pp = (mAdvFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mAdvFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvFrame *pp = (mAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CH_ID: return ulong2string(pp->getCH_ID());
        case FIELD_mAdvContent: {std::stringstream out; out << pp->getMAdvContent(i); return out.str();}
        default: return "";
    }
}

bool mAdvFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mAdvFrame *pp = (mAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CH_ID: pp->setCH_ID(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mAdvFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_mAdvContent: return omnetpp::opp_typename(typeid(mAdvClause));
        default: return nullptr;
    };
}

void *mAdvFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mAdvFrame *pp = (mAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_mAdvContent: return toVoidPtr(&pp->getMAdvContent(i)); break;
        default: return nullptr;
    }
}

Register_Class(mInAdvFrame)

mInAdvFrame::mInAdvFrame() : ::frameCtrl()
{
}

mInAdvFrame::mInAdvFrame(const mInAdvFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mInAdvFrame::~mInAdvFrame()
{
    delete [] this->dist;
}

mInAdvFrame& mInAdvFrame::operator=(const mInAdvFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mInAdvFrame::copy(const mInAdvFrame& other)
{
    this->currNodeId = other.currNodeId;
    delete [] this->dist;
    this->dist = (other.dist_arraysize==0) ? nullptr : new uint16_t[other.dist_arraysize];
    dist_arraysize = other.dist_arraysize;
    for (size_t i = 0; i < dist_arraysize; i++) {
        this->dist[i] = other.dist[i];
    }
    this->inspace = other.inspace;
}

void mInAdvFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->currNodeId);
    b->pack(dist_arraysize);
    doParsimArrayPacking(b,this->dist,dist_arraysize);
    doParsimPacking(b,this->inspace);
}

void mInAdvFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->currNodeId);
    delete [] this->dist;
    b->unpack(dist_arraysize);
    if (dist_arraysize == 0) {
        this->dist = nullptr;
    } else {
        this->dist = new uint16_t[dist_arraysize];
        doParsimArrayUnpacking(b,this->dist,dist_arraysize);
    }
    doParsimUnpacking(b,this->inspace);
}

uint8_t mInAdvFrame::getCurrNodeId() const
{
    return this->currNodeId;
}

void mInAdvFrame::setCurrNodeId(uint8_t currNodeId)
{
    handleChange();
    this->currNodeId = currNodeId;
}

size_t mInAdvFrame::getDistArraySize() const
{
    return dist_arraysize;
}

uint16_t mInAdvFrame::getDist(size_t k) const
{
    if (k >= dist_arraysize) throw omnetpp::cRuntimeError("Array of size dist_arraysize indexed by %lu", (unsigned long)k);
    return this->dist[k];
}

void mInAdvFrame::setDistSize(size_t newSize)
{
    handleChange();
    uint16_t *dist2 = (newSize==0) ? nullptr : new uint16_t[newSize];
    size_t minSize = dist_arraysize < newSize ? dist_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        dist2[i] = this->dist[i];
    for (size_t i = minSize; i < newSize; i++)
        dist2[i] = 0;
    delete [] this->dist;
    this->dist = dist2;
    dist_arraysize = newSize;
}

void mInAdvFrame::setDist(size_t k, uint16_t dist)
{
    if (k >= dist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    this->dist[k] = dist;
}

void mInAdvFrame::insertDist(size_t k, uint16_t dist)
{
    handleChange();
    if (k > dist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    size_t newSize = dist_arraysize + 1;
    uint16_t *dist2 = new uint16_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        dist2[i] = this->dist[i];
    dist2[k] = dist;
    for (i = k + 1; i < newSize; i++)
        dist2[i] = this->dist[i-1];
    delete [] this->dist;
    this->dist = dist2;
    dist_arraysize = newSize;
}

void mInAdvFrame::insertDist(uint16_t dist)
{
    insertDist(dist_arraysize, dist);
}

void mInAdvFrame::eraseDist(size_t k)
{
    if (k >= dist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    size_t newSize = dist_arraysize - 1;
    uint16_t *dist2 = (newSize == 0) ? nullptr : new uint16_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        dist2[i] = this->dist[i];
    for (i = k; i < newSize; i++)
        dist2[i] = this->dist[i+1];
    delete [] this->dist;
    this->dist = dist2;
    dist_arraysize = newSize;
}

uint8_t mInAdvFrame::getInspace() const
{
    return this->inspace;
}

void mInAdvFrame::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

class mInAdvFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_currNodeId,
        FIELD_dist,
        FIELD_inspace,
    };
  public:
    mInAdvFrameDescriptor();
    virtual ~mInAdvFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mInAdvFrameDescriptor)

mInAdvFrameDescriptor::mInAdvFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mInAdvFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mInAdvFrameDescriptor::~mInAdvFrameDescriptor()
{
    delete[] propertynames;
}

bool mInAdvFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mInAdvFrame *>(obj)!=nullptr;
}

const char **mInAdvFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mInAdvFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mInAdvFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mInAdvFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_currNodeId
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_dist
        FD_ISEDITABLE,    // FIELD_inspace
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mInAdvFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "currNodeId",
        "dist",
        "inspace",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mInAdvFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'c' && strcmp(fieldName, "currNodeId") == 0) return base+0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dist") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mInAdvFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_currNodeId
        "uint16_t",    // FIELD_dist
        "uint8_t",    // FIELD_inspace
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mInAdvFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_dist: {
            static const char *names[] = { "sizeSetter",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *mInAdvFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_dist:
            if (!strcmp(propertyname, "sizeSetter")) return "setDistSize";
            return nullptr;
        default: return nullptr;
    }
}

int mInAdvFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mInAdvFrame *pp = (mInAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_dist: return pp->getDistArraySize();
        default: return 0;
    }
}

const char *mInAdvFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvFrame *pp = (mInAdvFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mInAdvFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvFrame *pp = (mInAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_currNodeId: return ulong2string(pp->getCurrNodeId());
        case FIELD_dist: return ulong2string(pp->getDist(i));
        case FIELD_inspace: return ulong2string(pp->getInspace());
        default: return "";
    }
}

bool mInAdvFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mInAdvFrame *pp = (mInAdvFrame *)object; (void)pp;
    switch (field) {
        case FIELD_currNodeId: pp->setCurrNodeId(string2ulong(value)); return true;
        case FIELD_dist: pp->setDist(i,string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mInAdvFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mInAdvFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mInAdvFrame *pp = (mInAdvFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mJoinFrame)

mJoinFrame::mJoinFrame() : ::frameCtrl()
{
}

mJoinFrame::mJoinFrame(const mJoinFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mJoinFrame::~mJoinFrame()
{
}

mJoinFrame& mJoinFrame::operator=(const mJoinFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mJoinFrame::copy(const mJoinFrame& other)
{
    this->nodeId = other.nodeId;
    this->dist = other.dist;
}

void mJoinFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->dist);
}

void mJoinFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->dist);
}

uint8_t mJoinFrame::getNodeId() const
{
    return this->nodeId;
}

void mJoinFrame::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint16_t mJoinFrame::getDist() const
{
    return this->dist;
}

void mJoinFrame::setDist(uint16_t dist)
{
    handleChange();
    this->dist = dist;
}

class mJoinFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_nodeId,
        FIELD_dist,
    };
  public:
    mJoinFrameDescriptor();
    virtual ~mJoinFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mJoinFrameDescriptor)

mJoinFrameDescriptor::mJoinFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mJoinFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mJoinFrameDescriptor::~mJoinFrameDescriptor()
{
    delete[] propertynames;
}

bool mJoinFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mJoinFrame *>(obj)!=nullptr;
}

const char **mJoinFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mJoinFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mJoinFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int mJoinFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_dist
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *mJoinFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "nodeId",
        "dist",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int mJoinFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dist") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mJoinFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_nodeId
        "uint16_t",    // FIELD_dist
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **mJoinFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mJoinFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mJoinFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mJoinFrame *pp = (mJoinFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mJoinFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinFrame *pp = (mJoinFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mJoinFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinFrame *pp = (mJoinFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_dist: return ulong2string(pp->getDist());
        default: return "";
    }
}

bool mJoinFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mJoinFrame *pp = (mJoinFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_dist: pp->setDist(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mJoinFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mJoinFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mJoinFrame *pp = (mJoinFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mForRelayFrame)

mForRelayFrame::mForRelayFrame() : ::frameCtrl()
{
}

mForRelayFrame::mForRelayFrame(const mForRelayFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mForRelayFrame::~mForRelayFrame()
{
}

mForRelayFrame& mForRelayFrame::operator=(const mForRelayFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mForRelayFrame::copy(const mForRelayFrame& other)
{
    this->nodeId = other.nodeId;
    this->dist = other.dist;
}

void mForRelayFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->dist);
}

void mForRelayFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->dist);
}

uint8_t mForRelayFrame::getNodeId() const
{
    return this->nodeId;
}

void mForRelayFrame::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint16_t mForRelayFrame::getDist() const
{
    return this->dist;
}

void mForRelayFrame::setDist(uint16_t dist)
{
    handleChange();
    this->dist = dist;
}

class mForRelayFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_nodeId,
        FIELD_dist,
    };
  public:
    mForRelayFrameDescriptor();
    virtual ~mForRelayFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mForRelayFrameDescriptor)

mForRelayFrameDescriptor::mForRelayFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mForRelayFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mForRelayFrameDescriptor::~mForRelayFrameDescriptor()
{
    delete[] propertynames;
}

bool mForRelayFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mForRelayFrame *>(obj)!=nullptr;
}

const char **mForRelayFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mForRelayFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mForRelayFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int mForRelayFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_dist
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *mForRelayFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "nodeId",
        "dist",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int mForRelayFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dist") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mForRelayFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_nodeId
        "uint16_t",    // FIELD_dist
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **mForRelayFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mForRelayFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mForRelayFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mForRelayFrame *pp = (mForRelayFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mForRelayFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelayFrame *pp = (mForRelayFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mForRelayFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelayFrame *pp = (mForRelayFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_dist: return ulong2string(pp->getDist());
        default: return "";
    }
}

bool mForRelayFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mForRelayFrame *pp = (mForRelayFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_dist: pp->setDist(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mForRelayFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mForRelayFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mForRelayFrame *pp = (mForRelayFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRelayFrame)

mRelayFrame::mRelayFrame() : ::frameCtrl()
{
}

mRelayFrame::mRelayFrame(const mRelayFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mRelayFrame::~mRelayFrame()
{
    delete [] this->forRelayId;
    delete [] this->forRelayDist;
}

mRelayFrame& mRelayFrame::operator=(const mRelayFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRelayFrame::copy(const mRelayFrame& other)
{
    this->nodeId = other.nodeId;
    this->dist = other.dist;
    delete [] this->forRelayId;
    this->forRelayId = (other.forRelayId_arraysize==0) ? nullptr : new uint8_t[other.forRelayId_arraysize];
    forRelayId_arraysize = other.forRelayId_arraysize;
    for (size_t i = 0; i < forRelayId_arraysize; i++) {
        this->forRelayId[i] = other.forRelayId[i];
    }
    delete [] this->forRelayDist;
    this->forRelayDist = (other.forRelayDist_arraysize==0) ? nullptr : new uint16_t[other.forRelayDist_arraysize];
    forRelayDist_arraysize = other.forRelayDist_arraysize;
    for (size_t i = 0; i < forRelayDist_arraysize; i++) {
        this->forRelayDist[i] = other.forRelayDist[i];
    }
}

void mRelayFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->dist);
    b->pack(forRelayId_arraysize);
    doParsimArrayPacking(b,this->forRelayId,forRelayId_arraysize);
    b->pack(forRelayDist_arraysize);
    doParsimArrayPacking(b,this->forRelayDist,forRelayDist_arraysize);
}

void mRelayFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->dist);
    delete [] this->forRelayId;
    b->unpack(forRelayId_arraysize);
    if (forRelayId_arraysize == 0) {
        this->forRelayId = nullptr;
    } else {
        this->forRelayId = new uint8_t[forRelayId_arraysize];
        doParsimArrayUnpacking(b,this->forRelayId,forRelayId_arraysize);
    }
    delete [] this->forRelayDist;
    b->unpack(forRelayDist_arraysize);
    if (forRelayDist_arraysize == 0) {
        this->forRelayDist = nullptr;
    } else {
        this->forRelayDist = new uint16_t[forRelayDist_arraysize];
        doParsimArrayUnpacking(b,this->forRelayDist,forRelayDist_arraysize);
    }
}

uint8_t mRelayFrame::getNodeId() const
{
    return this->nodeId;
}

void mRelayFrame::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint16_t mRelayFrame::getDist() const
{
    return this->dist;
}

void mRelayFrame::setDist(uint16_t dist)
{
    handleChange();
    this->dist = dist;
}

size_t mRelayFrame::getForRelayIdArraySize() const
{
    return forRelayId_arraysize;
}

uint8_t mRelayFrame::getForRelayId(size_t k) const
{
    if (k >= forRelayId_arraysize) throw omnetpp::cRuntimeError("Array of size forRelayId_arraysize indexed by %lu", (unsigned long)k);
    return this->forRelayId[k];
}

void mRelayFrame::setRelayIdSize(size_t newSize)
{
    handleChange();
    uint8_t *forRelayId2 = (newSize==0) ? nullptr : new uint8_t[newSize];
    size_t minSize = forRelayId_arraysize < newSize ? forRelayId_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        forRelayId2[i] = this->forRelayId[i];
    for (size_t i = minSize; i < newSize; i++)
        forRelayId2[i] = 0;
    delete [] this->forRelayId;
    this->forRelayId = forRelayId2;
    forRelayId_arraysize = newSize;
}

void mRelayFrame::setForRelayId(size_t k, uint8_t forRelayId)
{
    if (k >= forRelayId_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    this->forRelayId[k] = forRelayId;
}

void mRelayFrame::insertForRelayId(size_t k, uint8_t forRelayId)
{
    handleChange();
    if (k > forRelayId_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    size_t newSize = forRelayId_arraysize + 1;
    uint8_t *forRelayId2 = new uint8_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        forRelayId2[i] = this->forRelayId[i];
    forRelayId2[k] = forRelayId;
    for (i = k + 1; i < newSize; i++)
        forRelayId2[i] = this->forRelayId[i-1];
    delete [] this->forRelayId;
    this->forRelayId = forRelayId2;
    forRelayId_arraysize = newSize;
}

void mRelayFrame::insertForRelayId(uint8_t forRelayId)
{
    insertForRelayId(forRelayId_arraysize, forRelayId);
}

void mRelayFrame::eraseForRelayId(size_t k)
{
    if (k >= forRelayId_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    size_t newSize = forRelayId_arraysize - 1;
    uint8_t *forRelayId2 = (newSize == 0) ? nullptr : new uint8_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        forRelayId2[i] = this->forRelayId[i];
    for (i = k; i < newSize; i++)
        forRelayId2[i] = this->forRelayId[i+1];
    delete [] this->forRelayId;
    this->forRelayId = forRelayId2;
    forRelayId_arraysize = newSize;
}

size_t mRelayFrame::getForRelayDistArraySize() const
{
    return forRelayDist_arraysize;
}

uint16_t mRelayFrame::getForRelayDist(size_t k) const
{
    if (k >= forRelayDist_arraysize) throw omnetpp::cRuntimeError("Array of size forRelayDist_arraysize indexed by %lu", (unsigned long)k);
    return this->forRelayDist[k];
}

void mRelayFrame::setRelayDistSize(size_t newSize)
{
    handleChange();
    uint16_t *forRelayDist2 = (newSize==0) ? nullptr : new uint16_t[newSize];
    size_t minSize = forRelayDist_arraysize < newSize ? forRelayDist_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        forRelayDist2[i] = this->forRelayDist[i];
    for (size_t i = minSize; i < newSize; i++)
        forRelayDist2[i] = 0;
    delete [] this->forRelayDist;
    this->forRelayDist = forRelayDist2;
    forRelayDist_arraysize = newSize;
}

void mRelayFrame::setForRelayDist(size_t k, uint16_t forRelayDist)
{
    if (k >= forRelayDist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    this->forRelayDist[k] = forRelayDist;
}

void mRelayFrame::insertForRelayDist(size_t k, uint16_t forRelayDist)
{
    handleChange();
    if (k > forRelayDist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    size_t newSize = forRelayDist_arraysize + 1;
    uint16_t *forRelayDist2 = new uint16_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        forRelayDist2[i] = this->forRelayDist[i];
    forRelayDist2[k] = forRelayDist;
    for (i = k + 1; i < newSize; i++)
        forRelayDist2[i] = this->forRelayDist[i-1];
    delete [] this->forRelayDist;
    this->forRelayDist = forRelayDist2;
    forRelayDist_arraysize = newSize;
}

void mRelayFrame::insertForRelayDist(uint16_t forRelayDist)
{
    insertForRelayDist(forRelayDist_arraysize, forRelayDist);
}

void mRelayFrame::eraseForRelayDist(size_t k)
{
    if (k >= forRelayDist_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    size_t newSize = forRelayDist_arraysize - 1;
    uint16_t *forRelayDist2 = (newSize == 0) ? nullptr : new uint16_t[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        forRelayDist2[i] = this->forRelayDist[i];
    for (i = k; i < newSize; i++)
        forRelayDist2[i] = this->forRelayDist[i+1];
    delete [] this->forRelayDist;
    this->forRelayDist = forRelayDist2;
    forRelayDist_arraysize = newSize;
}

class mRelayFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_nodeId,
        FIELD_dist,
        FIELD_forRelayId,
        FIELD_forRelayDist,
    };
  public:
    mRelayFrameDescriptor();
    virtual ~mRelayFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRelayFrameDescriptor)

mRelayFrameDescriptor::mRelayFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRelayFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mRelayFrameDescriptor::~mRelayFrameDescriptor()
{
    delete[] propertynames;
}

bool mRelayFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRelayFrame *>(obj)!=nullptr;
}

const char **mRelayFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRelayFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRelayFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int mRelayFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_dist
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_forRelayId
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_forRelayDist
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *mRelayFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "nodeId",
        "dist",
        "forRelayId",
        "forRelayDist",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int mRelayFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+0;
    if (fieldName[0] == 'd' && strcmp(fieldName, "dist") == 0) return base+1;
    if (fieldName[0] == 'f' && strcmp(fieldName, "forRelayId") == 0) return base+2;
    if (fieldName[0] == 'f' && strcmp(fieldName, "forRelayDist") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRelayFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_nodeId
        "uint16_t",    // FIELD_dist
        "uint8_t",    // FIELD_forRelayId
        "uint16_t",    // FIELD_forRelayDist
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **mRelayFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_forRelayId: {
            static const char *names[] = { "sizeSetter",  nullptr };
            return names;
        }
        case FIELD_forRelayDist: {
            static const char *names[] = { "sizeSetter",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *mRelayFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_forRelayId:
            if (!strcmp(propertyname, "sizeSetter")) return "setRelayIdSize";
            return nullptr;
        case FIELD_forRelayDist:
            if (!strcmp(propertyname, "sizeSetter")) return "setRelayDistSize";
            return nullptr;
        default: return nullptr;
    }
}

int mRelayFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRelayFrame *pp = (mRelayFrame *)object; (void)pp;
    switch (field) {
        case FIELD_forRelayId: return pp->getForRelayIdArraySize();
        case FIELD_forRelayDist: return pp->getForRelayDistArraySize();
        default: return 0;
    }
}

const char *mRelayFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelayFrame *pp = (mRelayFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRelayFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelayFrame *pp = (mRelayFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_dist: return ulong2string(pp->getDist());
        case FIELD_forRelayId: return ulong2string(pp->getForRelayId(i));
        case FIELD_forRelayDist: return ulong2string(pp->getForRelayDist(i));
        default: return "";
    }
}

bool mRelayFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRelayFrame *pp = (mRelayFrame *)object; (void)pp;
    switch (field) {
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_dist: pp->setDist(string2ulong(value)); return true;
        case FIELD_forRelayId: pp->setForRelayId(i,string2ulong(value)); return true;
        case FIELD_forRelayDist: pp->setForRelayDist(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRelayFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRelayFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRelayFrame *pp = (mRelayFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRReplyClause)

mRReplyClause::mRReplyClause() : ::inet::FieldsChunk()
{
}

mRReplyClause::mRReplyClause(const mRReplyClause& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

mRReplyClause::~mRReplyClause()
{
}

mRReplyClause& mRReplyClause::operator=(const mRReplyClause& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void mRReplyClause::copy(const mRReplyClause& other)
{
    this->rid = other.rid;
    this->frid = other.frid;
}

void mRReplyClause::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->rid);
    doParsimPacking(b,this->frid);
}

void mRReplyClause::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->rid);
    doParsimUnpacking(b,this->frid);
}

uint8_t mRReplyClause::getRid() const
{
    return this->rid;
}

void mRReplyClause::setRid(uint8_t rid)
{
    handleChange();
    this->rid = rid;
}

uint8_t mRReplyClause::getFrid() const
{
    return this->frid;
}

void mRReplyClause::setFrid(uint8_t frid)
{
    handleChange();
    this->frid = frid;
}

class mRReplyClauseDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_rid,
        FIELD_frid,
    };
  public:
    mRReplyClauseDescriptor();
    virtual ~mRReplyClauseDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRReplyClauseDescriptor)

mRReplyClauseDescriptor::mRReplyClauseDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRReplyClause)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

mRReplyClauseDescriptor::~mRReplyClauseDescriptor()
{
    delete[] propertynames;
}

bool mRReplyClauseDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRReplyClause *>(obj)!=nullptr;
}

const char **mRReplyClauseDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRReplyClauseDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRReplyClauseDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int mRReplyClauseDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_rid
        FD_ISEDITABLE,    // FIELD_frid
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *mRReplyClauseDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "rid",
        "frid",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int mRReplyClauseDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "rid") == 0) return base+0;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frid") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRReplyClauseDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_rid
        "uint8_t",    // FIELD_frid
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **mRReplyClauseDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRReplyClauseDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRReplyClauseDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRReplyClause *pp = (mRReplyClause *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mRReplyClauseDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyClause *pp = (mRReplyClause *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRReplyClauseDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyClause *pp = (mRReplyClause *)object; (void)pp;
    switch (field) {
        case FIELD_rid: return ulong2string(pp->getRid());
        case FIELD_frid: return ulong2string(pp->getFrid());
        default: return "";
    }
}

bool mRReplyClauseDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRReplyClause *pp = (mRReplyClause *)object; (void)pp;
    switch (field) {
        case FIELD_rid: pp->setRid(string2ulong(value)); return true;
        case FIELD_frid: pp->setFrid(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRReplyClauseDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRReplyClauseDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRReplyClause *pp = (mRReplyClause *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRReplyFrame)

mRReplyFrame::mRReplyFrame() : ::frameCtrl()
{
}

mRReplyFrame::mRReplyFrame(const mRReplyFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mRReplyFrame::~mRReplyFrame()
{
}

mRReplyFrame& mRReplyFrame::operator=(const mRReplyFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRReplyFrame::copy(const mRReplyFrame& other)
{
    this->clusterId = other.clusterId;
    for (size_t i = 0; i < CLUSTER_SPACE; i++) {
        this->replyContent[i] = other.replyContent[i];
    }
    this->frequency = other.frequency;
}

void mRReplyFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->clusterId);
    doParsimArrayPacking(b,this->replyContent,CLUSTER_SPACE);
    doParsimPacking(b,this->frequency);
}

void mRReplyFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->clusterId);
    doParsimArrayUnpacking(b,this->replyContent,CLUSTER_SPACE);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mRReplyFrame::getClusterId() const
{
    return this->clusterId;
}

void mRReplyFrame::setClusterId(uint8_t clusterId)
{
    handleChange();
    this->clusterId = clusterId;
}

size_t mRReplyFrame::getReplyContentArraySize() const
{
    return CLUSTER_SPACE;
}

const mRReplyClause& mRReplyFrame::getReplyContent(size_t k) const
{
    if (k >= CLUSTER_SPACE) throw omnetpp::cRuntimeError("Array of size CLUSTER_SPACE indexed by %lu", (unsigned long)k);
    return this->replyContent[k];
}

void mRReplyFrame::setReplyContent(size_t k, const mRReplyClause& replyContent)
{
    if (k >= CLUSTER_SPACE) throw omnetpp::cRuntimeError("Array of size CLUSTER_SPACE indexed by %lu", (unsigned long)k);
    handleChange();
    this->replyContent[k] = replyContent;
}

uint8_t mRReplyFrame::getFrequency() const
{
    return this->frequency;
}

void mRReplyFrame::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mRReplyFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_clusterId,
        FIELD_replyContent,
        FIELD_frequency,
    };
  public:
    mRReplyFrameDescriptor();
    virtual ~mRReplyFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRReplyFrameDescriptor)

mRReplyFrameDescriptor::mRReplyFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRReplyFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mRReplyFrameDescriptor::~mRReplyFrameDescriptor()
{
    delete[] propertynames;
}

bool mRReplyFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRReplyFrame *>(obj)!=nullptr;
}

const char **mRReplyFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRReplyFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRReplyFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mRReplyFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_clusterId
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_replyContent
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mRReplyFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "clusterId",
        "replyContent",
        "frequency",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mRReplyFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'c' && strcmp(fieldName, "clusterId") == 0) return base+0;
    if (fieldName[0] == 'r' && strcmp(fieldName, "replyContent") == 0) return base+1;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRReplyFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_clusterId
        "mRReplyClause",    // FIELD_replyContent
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mRReplyFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRReplyFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRReplyFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRReplyFrame *pp = (mRReplyFrame *)object; (void)pp;
    switch (field) {
        case FIELD_replyContent: return CLUSTER_SPACE;
        default: return 0;
    }
}

const char *mRReplyFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyFrame *pp = (mRReplyFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRReplyFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyFrame *pp = (mRReplyFrame *)object; (void)pp;
    switch (field) {
        case FIELD_clusterId: return ulong2string(pp->getClusterId());
        case FIELD_replyContent: {std::stringstream out; out << pp->getReplyContent(i); return out.str();}
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mRReplyFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRReplyFrame *pp = (mRReplyFrame *)object; (void)pp;
    switch (field) {
        case FIELD_clusterId: pp->setClusterId(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRReplyFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_replyContent: return omnetpp::opp_typename(typeid(mRReplyClause));
        default: return nullptr;
    };
}

void *mRReplyFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRReplyFrame *pp = (mRReplyFrame *)object; (void)pp;
    switch (field) {
        case FIELD_replyContent: return toVoidPtr(&pp->getReplyContent(i)); break;
        default: return nullptr;
    }
}

Register_Class(mScheduleFrame)

mScheduleFrame::mScheduleFrame() : ::frameCtrl()
{
}

mScheduleFrame::mScheduleFrame(const mScheduleFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

mScheduleFrame::~mScheduleFrame()
{
}

mScheduleFrame& mScheduleFrame::operator=(const mScheduleFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mScheduleFrame::copy(const mScheduleFrame& other)
{
    this->CH_ID = other.CH_ID;
    this->RC_ID = other.RC_ID;
    this->inspace = other.inspace;
    for (size_t i = 0; i < CLUSTER_SPACE; i++) {
        this->destIds[i] = other.destIds[i];
    }
    this->frequency = other.frequency;
}

void mScheduleFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->CH_ID);
    doParsimPacking(b,this->RC_ID);
    doParsimPacking(b,this->inspace);
    doParsimArrayPacking(b,this->destIds,CLUSTER_SPACE);
    doParsimPacking(b,this->frequency);
}

void mScheduleFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->CH_ID);
    doParsimUnpacking(b,this->RC_ID);
    doParsimUnpacking(b,this->inspace);
    doParsimArrayUnpacking(b,this->destIds,CLUSTER_SPACE);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mScheduleFrame::getCH_ID() const
{
    return this->CH_ID;
}

void mScheduleFrame::setCH_ID(uint8_t CH_ID)
{
    handleChange();
    this->CH_ID = CH_ID;
}

uint8_t mScheduleFrame::getRC_ID() const
{
    return this->RC_ID;
}

void mScheduleFrame::setRC_ID(uint8_t RC_ID)
{
    handleChange();
    this->RC_ID = RC_ID;
}

uint8_t mScheduleFrame::getInspace() const
{
    return this->inspace;
}

void mScheduleFrame::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

size_t mScheduleFrame::getDestIdsArraySize() const
{
    return CLUSTER_SPACE;
}

uint8_t mScheduleFrame::getDestIds(size_t k) const
{
    if (k >= CLUSTER_SPACE) throw omnetpp::cRuntimeError("Array of size CLUSTER_SPACE indexed by %lu", (unsigned long)k);
    return this->destIds[k];
}

void mScheduleFrame::setDestIds(size_t k, uint8_t destIds)
{
    if (k >= CLUSTER_SPACE) throw omnetpp::cRuntimeError("Array of size CLUSTER_SPACE indexed by %lu", (unsigned long)k);
    handleChange();
    this->destIds[k] = destIds;
}

uint8_t mScheduleFrame::getFrequency() const
{
    return this->frequency;
}

void mScheduleFrame::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mScheduleFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_CH_ID,
        FIELD_RC_ID,
        FIELD_inspace,
        FIELD_destIds,
        FIELD_frequency,
    };
  public:
    mScheduleFrameDescriptor();
    virtual ~mScheduleFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mScheduleFrameDescriptor)

mScheduleFrameDescriptor::mScheduleFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mScheduleFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

mScheduleFrameDescriptor::~mScheduleFrameDescriptor()
{
    delete[] propertynames;
}

bool mScheduleFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mScheduleFrame *>(obj)!=nullptr;
}

const char **mScheduleFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mScheduleFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mScheduleFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int mScheduleFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_CH_ID
        FD_ISEDITABLE,    // FIELD_RC_ID
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_destIds
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *mScheduleFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "CH_ID",
        "RC_ID",
        "inspace",
        "destIds",
        "frequency",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int mScheduleFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CH_ID") == 0) return base+0;
    if (fieldName[0] == 'R' && strcmp(fieldName, "RC_ID") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    if (fieldName[0] == 'd' && strcmp(fieldName, "destIds") == 0) return base+3;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mScheduleFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_CH_ID
        "uint8_t",    // FIELD_RC_ID
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_destIds
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **mScheduleFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mScheduleFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mScheduleFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mScheduleFrame *pp = (mScheduleFrame *)object; (void)pp;
    switch (field) {
        case FIELD_destIds: return CLUSTER_SPACE;
        default: return 0;
    }
}

const char *mScheduleFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleFrame *pp = (mScheduleFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mScheduleFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleFrame *pp = (mScheduleFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CH_ID: return ulong2string(pp->getCH_ID());
        case FIELD_RC_ID: return ulong2string(pp->getRC_ID());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_destIds: return ulong2string(pp->getDestIds(i));
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mScheduleFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mScheduleFrame *pp = (mScheduleFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CH_ID: pp->setCH_ID(string2ulong(value)); return true;
        case FIELD_RC_ID: pp->setRC_ID(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_destIds: pp->setDestIds(i,string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mScheduleFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mScheduleFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mScheduleFrame *pp = (mScheduleFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mAdvertisementDirected)

mAdvertisementDirected::mAdvertisementDirected() : ::frameCtrl()
{
}

mAdvertisementDirected::mAdvertisementDirected(const mAdvertisementDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mAdvertisementDirected::~mAdvertisementDirected()
{
}

mAdvertisementDirected& mAdvertisementDirected::operator=(const mAdvertisementDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mAdvertisementDirected::copy(const mAdvertisementDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mAdvertisementDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mAdvertisementDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mAdvertisementDirected::getState() const
{
    return this->state;
}

void mAdvertisementDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mAdvertisementDirected::getNodeId() const
{
    return this->nodeId;
}

void mAdvertisementDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mAdvertisementDirected::getInspace() const
{
    return this->inspace;
}

void mAdvertisementDirected::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mAdvertisementDirected::getFrequency() const
{
    return this->frequency;
}

void mAdvertisementDirected::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mAdvertisementDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mAdvertisementDirectedDescriptor();
    virtual ~mAdvertisementDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mAdvertisementDirectedDescriptor)

mAdvertisementDirectedDescriptor::mAdvertisementDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mAdvertisementDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mAdvertisementDirectedDescriptor::~mAdvertisementDirectedDescriptor()
{
    delete[] propertynames;
}

bool mAdvertisementDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mAdvertisementDirected *>(obj)!=nullptr;
}

const char **mAdvertisementDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mAdvertisementDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mAdvertisementDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int mAdvertisementDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *mAdvertisementDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int mAdvertisementDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mAdvertisementDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **mAdvertisementDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mAdvertisementDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mAdvertisementDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementDirected *pp = (mAdvertisementDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mAdvertisementDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementDirected *pp = (mAdvertisementDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mAdvertisementDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementDirected *pp = (mAdvertisementDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mAdvertisementDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementDirected *pp = (mAdvertisementDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mAdvertisementDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mAdvertisementDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementDirected *pp = (mAdvertisementDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mJoinDirected)

mJoinDirected::mJoinDirected() : ::frameCtrl()
{
}

mJoinDirected::mJoinDirected(const mJoinDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mJoinDirected::~mJoinDirected()
{
}

mJoinDirected& mJoinDirected::operator=(const mJoinDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mJoinDirected::copy(const mJoinDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->azimuth = other.azimuth;
}

void mJoinDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->azimuth);
}

void mJoinDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->azimuth);
}

uint8_t mJoinDirected::getState() const
{
    return this->state;
}

void mJoinDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mJoinDirected::getNodeId() const
{
    return this->nodeId;
}

void mJoinDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mJoinDirected::getAzimuth() const
{
    return this->azimuth;
}

void mJoinDirected::setAzimuth(uint8_t azimuth)
{
    handleChange();
    this->azimuth = azimuth;
}

class mJoinDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_azimuth,
    };
  public:
    mJoinDirectedDescriptor();
    virtual ~mJoinDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mJoinDirectedDescriptor)

mJoinDirectedDescriptor::mJoinDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mJoinDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mJoinDirectedDescriptor::~mJoinDirectedDescriptor()
{
    delete[] propertynames;
}

bool mJoinDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mJoinDirected *>(obj)!=nullptr;
}

const char **mJoinDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mJoinDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mJoinDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mJoinDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mJoinDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "azimuth",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mJoinDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'a' && strcmp(fieldName, "azimuth") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mJoinDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mJoinDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mJoinDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mJoinDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mJoinDirected *pp = (mJoinDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mJoinDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinDirected *pp = (mJoinDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mJoinDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinDirected *pp = (mJoinDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_azimuth: return ulong2string(pp->getAzimuth());
        default: return "";
    }
}

bool mJoinDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mJoinDirected *pp = (mJoinDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_azimuth: pp->setAzimuth(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mJoinDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mJoinDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mJoinDirected *pp = (mJoinDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mScheduleDirected)

mScheduleDirected::mScheduleDirected() : ::frameCtrl()
{
}

mScheduleDirected::mScheduleDirected(const mScheduleDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mScheduleDirected::~mScheduleDirected()
{
}

mScheduleDirected& mScheduleDirected::operator=(const mScheduleDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mScheduleDirected::copy(const mScheduleDirected& other)
{
    this->state = other.state;
    this->CHId = other.CHId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mScheduleDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->CHId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mScheduleDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->CHId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mScheduleDirected::getState() const
{
    return this->state;
}

void mScheduleDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mScheduleDirected::getCHId() const
{
    return this->CHId;
}

void mScheduleDirected::setCHId(uint8_t CHId)
{
    handleChange();
    this->CHId = CHId;
}

uint8_t mScheduleDirected::getInspace() const
{
    return this->inspace;
}

void mScheduleDirected::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mScheduleDirected::getFrequency() const
{
    return this->frequency;
}

void mScheduleDirected::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mScheduleDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_CHId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mScheduleDirectedDescriptor();
    virtual ~mScheduleDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mScheduleDirectedDescriptor)

mScheduleDirectedDescriptor::mScheduleDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mScheduleDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mScheduleDirectedDescriptor::~mScheduleDirectedDescriptor()
{
    delete[] propertynames;
}

bool mScheduleDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mScheduleDirected *>(obj)!=nullptr;
}

const char **mScheduleDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mScheduleDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mScheduleDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int mScheduleDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_CHId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *mScheduleDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "CHId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int mScheduleDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CHId") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mScheduleDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_CHId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **mScheduleDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mScheduleDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mScheduleDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mScheduleDirected *pp = (mScheduleDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mScheduleDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleDirected *pp = (mScheduleDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mScheduleDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleDirected *pp = (mScheduleDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_CHId: return ulong2string(pp->getCHId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mScheduleDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mScheduleDirected *pp = (mScheduleDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_CHId: pp->setCHId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mScheduleDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mScheduleDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mScheduleDirected *pp = (mScheduleDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mInAdvDirected)

mInAdvDirected::mInAdvDirected() : ::frameCtrl()
{
}

mInAdvDirected::mInAdvDirected(const mInAdvDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mInAdvDirected::~mInAdvDirected()
{
}

mInAdvDirected& mInAdvDirected::operator=(const mInAdvDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mInAdvDirected::copy(const mInAdvDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->CHId = other.CHId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mInAdvDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->CHId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mInAdvDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->CHId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mInAdvDirected::getState() const
{
    return this->state;
}

void mInAdvDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mInAdvDirected::getNodeId() const
{
    return this->nodeId;
}

void mInAdvDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mInAdvDirected::getCHId() const
{
    return this->CHId;
}

void mInAdvDirected::setCHId(uint8_t CHId)
{
    handleChange();
    this->CHId = CHId;
}

uint8_t mInAdvDirected::getInspace() const
{
    return this->inspace;
}

void mInAdvDirected::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mInAdvDirected::getFrequency() const
{
    return this->frequency;
}

void mInAdvDirected::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mInAdvDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_CHId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mInAdvDirectedDescriptor();
    virtual ~mInAdvDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mInAdvDirectedDescriptor)

mInAdvDirectedDescriptor::mInAdvDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mInAdvDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mInAdvDirectedDescriptor::~mInAdvDirectedDescriptor()
{
    delete[] propertynames;
}

bool mInAdvDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mInAdvDirected *>(obj)!=nullptr;
}

const char **mInAdvDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mInAdvDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mInAdvDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int mInAdvDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_CHId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *mInAdvDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "CHId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int mInAdvDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CHId") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+3;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mInAdvDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_CHId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **mInAdvDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mInAdvDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mInAdvDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mInAdvDirected *pp = (mInAdvDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mInAdvDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvDirected *pp = (mInAdvDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mInAdvDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvDirected *pp = (mInAdvDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_CHId: return ulong2string(pp->getCHId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mInAdvDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mInAdvDirected *pp = (mInAdvDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_CHId: pp->setCHId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mInAdvDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mInAdvDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mInAdvDirected *pp = (mInAdvDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mForRelayDirected)

mForRelayDirected::mForRelayDirected() : ::frameCtrl()
{
}

mForRelayDirected::mForRelayDirected(const mForRelayDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mForRelayDirected::~mForRelayDirected()
{
}

mForRelayDirected& mForRelayDirected::operator=(const mForRelayDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mForRelayDirected::copy(const mForRelayDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->azimuth = other.azimuth;
}

void mForRelayDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->azimuth);
}

void mForRelayDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->azimuth);
}

uint8_t mForRelayDirected::getState() const
{
    return this->state;
}

void mForRelayDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mForRelayDirected::getNodeId() const
{
    return this->nodeId;
}

void mForRelayDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mForRelayDirected::getAzimuth() const
{
    return this->azimuth;
}

void mForRelayDirected::setAzimuth(uint8_t azimuth)
{
    handleChange();
    this->azimuth = azimuth;
}

class mForRelayDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_azimuth,
    };
  public:
    mForRelayDirectedDescriptor();
    virtual ~mForRelayDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mForRelayDirectedDescriptor)

mForRelayDirectedDescriptor::mForRelayDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mForRelayDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mForRelayDirectedDescriptor::~mForRelayDirectedDescriptor()
{
    delete[] propertynames;
}

bool mForRelayDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mForRelayDirected *>(obj)!=nullptr;
}

const char **mForRelayDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mForRelayDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mForRelayDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mForRelayDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mForRelayDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "azimuth",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mForRelayDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'a' && strcmp(fieldName, "azimuth") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mForRelayDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mForRelayDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mForRelayDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mForRelayDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mForRelayDirected *pp = (mForRelayDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mForRelayDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelayDirected *pp = (mForRelayDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mForRelayDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelayDirected *pp = (mForRelayDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_azimuth: return ulong2string(pp->getAzimuth());
        default: return "";
    }
}

bool mForRelayDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mForRelayDirected *pp = (mForRelayDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_azimuth: pp->setAzimuth(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mForRelayDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mForRelayDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mForRelayDirected *pp = (mForRelayDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRelayDirected)

mRelayDirected::mRelayDirected() : ::frameCtrl()
{
}

mRelayDirected::mRelayDirected(const mRelayDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mRelayDirected::~mRelayDirected()
{
}

mRelayDirected& mRelayDirected::operator=(const mRelayDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRelayDirected::copy(const mRelayDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->forrelayid = other.forrelayid;
}

void mRelayDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->forrelayid);
}

void mRelayDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->forrelayid);
}

uint8_t mRelayDirected::getState() const
{
    return this->state;
}

void mRelayDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mRelayDirected::getNodeId() const
{
    return this->nodeId;
}

void mRelayDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mRelayDirected::getForrelayid() const
{
    return this->forrelayid;
}

void mRelayDirected::setForrelayid(uint8_t forrelayid)
{
    handleChange();
    this->forrelayid = forrelayid;
}

class mRelayDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_forrelayid,
    };
  public:
    mRelayDirectedDescriptor();
    virtual ~mRelayDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRelayDirectedDescriptor)

mRelayDirectedDescriptor::mRelayDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRelayDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mRelayDirectedDescriptor::~mRelayDirectedDescriptor()
{
    delete[] propertynames;
}

bool mRelayDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRelayDirected *>(obj)!=nullptr;
}

const char **mRelayDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRelayDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRelayDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mRelayDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_forrelayid
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mRelayDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "forrelayid",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mRelayDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'f' && strcmp(fieldName, "forrelayid") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRelayDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_forrelayid
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mRelayDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRelayDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRelayDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRelayDirected *pp = (mRelayDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mRelayDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelayDirected *pp = (mRelayDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRelayDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelayDirected *pp = (mRelayDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_forrelayid: return ulong2string(pp->getForrelayid());
        default: return "";
    }
}

bool mRelayDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRelayDirected *pp = (mRelayDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_forrelayid: pp->setForrelayid(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRelayDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRelayDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRelayDirected *pp = (mRelayDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRReplyDirected)

mRReplyDirected::mRReplyDirected() : ::frameCtrl()
{
}

mRReplyDirected::mRReplyDirected(const mRReplyDirected& other) : ::frameCtrl(other)
{
    copy(other);
}

mRReplyDirected::~mRReplyDirected()
{
}

mRReplyDirected& mRReplyDirected::operator=(const mRReplyDirected& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRReplyDirected::copy(const mRReplyDirected& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->frid = other.frid;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mRReplyDirected::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->frid);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mRReplyDirected::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->frid);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mRReplyDirected::getState() const
{
    return this->state;
}

void mRReplyDirected::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mRReplyDirected::getNodeId() const
{
    return this->nodeId;
}

void mRReplyDirected::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mRReplyDirected::getFrid() const
{
    return this->frid;
}

void mRReplyDirected::setFrid(uint8_t frid)
{
    handleChange();
    this->frid = frid;
}

uint8_t mRReplyDirected::getInspace() const
{
    return this->inspace;
}

void mRReplyDirected::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mRReplyDirected::getFrequency() const
{
    return this->frequency;
}

void mRReplyDirected::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mRReplyDirectedDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_frid,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mRReplyDirectedDescriptor();
    virtual ~mRReplyDirectedDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRReplyDirectedDescriptor)

mRReplyDirectedDescriptor::mRReplyDirectedDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRReplyDirected)), "frameCtrl")
{
    propertynames = nullptr;
}

mRReplyDirectedDescriptor::~mRReplyDirectedDescriptor()
{
    delete[] propertynames;
}

bool mRReplyDirectedDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRReplyDirected *>(obj)!=nullptr;
}

const char **mRReplyDirectedDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRReplyDirectedDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRReplyDirectedDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int mRReplyDirectedDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_frid
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *mRReplyDirectedDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "frid",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int mRReplyDirectedDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frid") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+3;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRReplyDirectedDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_frid
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **mRReplyDirectedDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRReplyDirectedDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRReplyDirectedDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRReplyDirected *pp = (mRReplyDirected *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mRReplyDirectedDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyDirected *pp = (mRReplyDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRReplyDirectedDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplyDirected *pp = (mRReplyDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_frid: return ulong2string(pp->getFrid());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mRReplyDirectedDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRReplyDirected *pp = (mRReplyDirected *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_frid: pp->setFrid(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRReplyDirectedDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRReplyDirectedDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRReplyDirected *pp = (mRReplyDirected *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mAdvertisementSidelobe)

mAdvertisementSidelobe::mAdvertisementSidelobe() : ::frameCtrl()
{
}

mAdvertisementSidelobe::mAdvertisementSidelobe(const mAdvertisementSidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mAdvertisementSidelobe::~mAdvertisementSidelobe()
{
}

mAdvertisementSidelobe& mAdvertisementSidelobe::operator=(const mAdvertisementSidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mAdvertisementSidelobe::copy(const mAdvertisementSidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mAdvertisementSidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mAdvertisementSidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mAdvertisementSidelobe::getState() const
{
    return this->state;
}

void mAdvertisementSidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mAdvertisementSidelobe::getNodeId() const
{
    return this->nodeId;
}

void mAdvertisementSidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mAdvertisementSidelobe::getInspace() const
{
    return this->inspace;
}

void mAdvertisementSidelobe::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mAdvertisementSidelobe::getFrequency() const
{
    return this->frequency;
}

void mAdvertisementSidelobe::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mAdvertisementSidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mAdvertisementSidelobeDescriptor();
    virtual ~mAdvertisementSidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mAdvertisementSidelobeDescriptor)

mAdvertisementSidelobeDescriptor::mAdvertisementSidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mAdvertisementSidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mAdvertisementSidelobeDescriptor::~mAdvertisementSidelobeDescriptor()
{
    delete[] propertynames;
}

bool mAdvertisementSidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mAdvertisementSidelobe *>(obj)!=nullptr;
}

const char **mAdvertisementSidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mAdvertisementSidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mAdvertisementSidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int mAdvertisementSidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *mAdvertisementSidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int mAdvertisementSidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mAdvertisementSidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **mAdvertisementSidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mAdvertisementSidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mAdvertisementSidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementSidelobe *pp = (mAdvertisementSidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mAdvertisementSidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementSidelobe *pp = (mAdvertisementSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mAdvertisementSidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementSidelobe *pp = (mAdvertisementSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mAdvertisementSidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementSidelobe *pp = (mAdvertisementSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mAdvertisementSidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mAdvertisementSidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mAdvertisementSidelobe *pp = (mAdvertisementSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mJoinSidelobe)

mJoinSidelobe::mJoinSidelobe() : ::frameCtrl()
{
}

mJoinSidelobe::mJoinSidelobe(const mJoinSidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mJoinSidelobe::~mJoinSidelobe()
{
}

mJoinSidelobe& mJoinSidelobe::operator=(const mJoinSidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mJoinSidelobe::copy(const mJoinSidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->azimuth = other.azimuth;
}

void mJoinSidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->azimuth);
}

void mJoinSidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->azimuth);
}

uint8_t mJoinSidelobe::getState() const
{
    return this->state;
}

void mJoinSidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mJoinSidelobe::getNodeId() const
{
    return this->nodeId;
}

void mJoinSidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mJoinSidelobe::getAzimuth() const
{
    return this->azimuth;
}

void mJoinSidelobe::setAzimuth(uint8_t azimuth)
{
    handleChange();
    this->azimuth = azimuth;
}

class mJoinSidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_azimuth,
    };
  public:
    mJoinSidelobeDescriptor();
    virtual ~mJoinSidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mJoinSidelobeDescriptor)

mJoinSidelobeDescriptor::mJoinSidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mJoinSidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mJoinSidelobeDescriptor::~mJoinSidelobeDescriptor()
{
    delete[] propertynames;
}

bool mJoinSidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mJoinSidelobe *>(obj)!=nullptr;
}

const char **mJoinSidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mJoinSidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mJoinSidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mJoinSidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mJoinSidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "azimuth",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mJoinSidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'a' && strcmp(fieldName, "azimuth") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mJoinSidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mJoinSidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mJoinSidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mJoinSidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mJoinSidelobe *pp = (mJoinSidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mJoinSidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinSidelobe *pp = (mJoinSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mJoinSidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mJoinSidelobe *pp = (mJoinSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_azimuth: return ulong2string(pp->getAzimuth());
        default: return "";
    }
}

bool mJoinSidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mJoinSidelobe *pp = (mJoinSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_azimuth: pp->setAzimuth(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mJoinSidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mJoinSidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mJoinSidelobe *pp = (mJoinSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mScheduleSidelobe)

mScheduleSidelobe::mScheduleSidelobe() : ::frameCtrl()
{
}

mScheduleSidelobe::mScheduleSidelobe(const mScheduleSidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mScheduleSidelobe::~mScheduleSidelobe()
{
}

mScheduleSidelobe& mScheduleSidelobe::operator=(const mScheduleSidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mScheduleSidelobe::copy(const mScheduleSidelobe& other)
{
    this->state = other.state;
    this->CHId = other.CHId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mScheduleSidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->CHId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mScheduleSidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->CHId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mScheduleSidelobe::getState() const
{
    return this->state;
}

void mScheduleSidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mScheduleSidelobe::getCHId() const
{
    return this->CHId;
}

void mScheduleSidelobe::setCHId(uint8_t CHId)
{
    handleChange();
    this->CHId = CHId;
}

uint8_t mScheduleSidelobe::getInspace() const
{
    return this->inspace;
}

void mScheduleSidelobe::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mScheduleSidelobe::getFrequency() const
{
    return this->frequency;
}

void mScheduleSidelobe::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mScheduleSidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_CHId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mScheduleSidelobeDescriptor();
    virtual ~mScheduleSidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mScheduleSidelobeDescriptor)

mScheduleSidelobeDescriptor::mScheduleSidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mScheduleSidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mScheduleSidelobeDescriptor::~mScheduleSidelobeDescriptor()
{
    delete[] propertynames;
}

bool mScheduleSidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mScheduleSidelobe *>(obj)!=nullptr;
}

const char **mScheduleSidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mScheduleSidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mScheduleSidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int mScheduleSidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_CHId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *mScheduleSidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "CHId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int mScheduleSidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CHId") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+2;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mScheduleSidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_CHId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **mScheduleSidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mScheduleSidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mScheduleSidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mScheduleSidelobe *pp = (mScheduleSidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mScheduleSidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleSidelobe *pp = (mScheduleSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mScheduleSidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mScheduleSidelobe *pp = (mScheduleSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_CHId: return ulong2string(pp->getCHId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mScheduleSidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mScheduleSidelobe *pp = (mScheduleSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_CHId: pp->setCHId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mScheduleSidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mScheduleSidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mScheduleSidelobe *pp = (mScheduleSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mInAdvSidelobe)

mInAdvSidelobe::mInAdvSidelobe() : ::frameCtrl()
{
}

mInAdvSidelobe::mInAdvSidelobe(const mInAdvSidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mInAdvSidelobe::~mInAdvSidelobe()
{
}

mInAdvSidelobe& mInAdvSidelobe::operator=(const mInAdvSidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mInAdvSidelobe::copy(const mInAdvSidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->CHId = other.CHId;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mInAdvSidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->CHId);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mInAdvSidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->CHId);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mInAdvSidelobe::getState() const
{
    return this->state;
}

void mInAdvSidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mInAdvSidelobe::getNodeId() const
{
    return this->nodeId;
}

void mInAdvSidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mInAdvSidelobe::getCHId() const
{
    return this->CHId;
}

void mInAdvSidelobe::setCHId(uint8_t CHId)
{
    handleChange();
    this->CHId = CHId;
}

uint8_t mInAdvSidelobe::getInspace() const
{
    return this->inspace;
}

void mInAdvSidelobe::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mInAdvSidelobe::getFrequency() const
{
    return this->frequency;
}

void mInAdvSidelobe::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mInAdvSidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_CHId,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mInAdvSidelobeDescriptor();
    virtual ~mInAdvSidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mInAdvSidelobeDescriptor)

mInAdvSidelobeDescriptor::mInAdvSidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mInAdvSidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mInAdvSidelobeDescriptor::~mInAdvSidelobeDescriptor()
{
    delete[] propertynames;
}

bool mInAdvSidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mInAdvSidelobe *>(obj)!=nullptr;
}

const char **mInAdvSidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mInAdvSidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mInAdvSidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int mInAdvSidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_CHId
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *mInAdvSidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "CHId",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int mInAdvSidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CHId") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+3;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mInAdvSidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_CHId
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **mInAdvSidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mInAdvSidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mInAdvSidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mInAdvSidelobe *pp = (mInAdvSidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mInAdvSidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvSidelobe *pp = (mInAdvSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mInAdvSidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mInAdvSidelobe *pp = (mInAdvSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_CHId: return ulong2string(pp->getCHId());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mInAdvSidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mInAdvSidelobe *pp = (mInAdvSidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_CHId: pp->setCHId(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mInAdvSidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mInAdvSidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mInAdvSidelobe *pp = (mInAdvSidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mForRelaySidelobe)

mForRelaySidelobe::mForRelaySidelobe() : ::frameCtrl()
{
}

mForRelaySidelobe::mForRelaySidelobe(const mForRelaySidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mForRelaySidelobe::~mForRelaySidelobe()
{
}

mForRelaySidelobe& mForRelaySidelobe::operator=(const mForRelaySidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mForRelaySidelobe::copy(const mForRelaySidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->azimuth = other.azimuth;
}

void mForRelaySidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->azimuth);
}

void mForRelaySidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->azimuth);
}

uint8_t mForRelaySidelobe::getState() const
{
    return this->state;
}

void mForRelaySidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mForRelaySidelobe::getNodeId() const
{
    return this->nodeId;
}

void mForRelaySidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mForRelaySidelobe::getAzimuth() const
{
    return this->azimuth;
}

void mForRelaySidelobe::setAzimuth(uint8_t azimuth)
{
    handleChange();
    this->azimuth = azimuth;
}

class mForRelaySidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_azimuth,
    };
  public:
    mForRelaySidelobeDescriptor();
    virtual ~mForRelaySidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mForRelaySidelobeDescriptor)

mForRelaySidelobeDescriptor::mForRelaySidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mForRelaySidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mForRelaySidelobeDescriptor::~mForRelaySidelobeDescriptor()
{
    delete[] propertynames;
}

bool mForRelaySidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mForRelaySidelobe *>(obj)!=nullptr;
}

const char **mForRelaySidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mForRelaySidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mForRelaySidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mForRelaySidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mForRelaySidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "azimuth",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mForRelaySidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'a' && strcmp(fieldName, "azimuth") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mForRelaySidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_azimuth
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mForRelaySidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mForRelaySidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mForRelaySidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mForRelaySidelobe *pp = (mForRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mForRelaySidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelaySidelobe *pp = (mForRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mForRelaySidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mForRelaySidelobe *pp = (mForRelaySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_azimuth: return ulong2string(pp->getAzimuth());
        default: return "";
    }
}

bool mForRelaySidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mForRelaySidelobe *pp = (mForRelaySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_azimuth: pp->setAzimuth(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mForRelaySidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mForRelaySidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mForRelaySidelobe *pp = (mForRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRelaySidelobe)

mRelaySidelobe::mRelaySidelobe() : ::frameCtrl()
{
}

mRelaySidelobe::mRelaySidelobe(const mRelaySidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mRelaySidelobe::~mRelaySidelobe()
{
}

mRelaySidelobe& mRelaySidelobe::operator=(const mRelaySidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRelaySidelobe::copy(const mRelaySidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->forrelaynum = other.forrelaynum;
}

void mRelaySidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->forrelaynum);
}

void mRelaySidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->forrelaynum);
}

uint8_t mRelaySidelobe::getState() const
{
    return this->state;
}

void mRelaySidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mRelaySidelobe::getNodeId() const
{
    return this->nodeId;
}

void mRelaySidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mRelaySidelobe::getForrelaynum() const
{
    return this->forrelaynum;
}

void mRelaySidelobe::setForrelaynum(uint8_t forrelaynum)
{
    handleChange();
    this->forrelaynum = forrelaynum;
}

class mRelaySidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_forrelaynum,
    };
  public:
    mRelaySidelobeDescriptor();
    virtual ~mRelaySidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRelaySidelobeDescriptor)

mRelaySidelobeDescriptor::mRelaySidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRelaySidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mRelaySidelobeDescriptor::~mRelaySidelobeDescriptor()
{
    delete[] propertynames;
}

bool mRelaySidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRelaySidelobe *>(obj)!=nullptr;
}

const char **mRelaySidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRelaySidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRelaySidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int mRelaySidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_forrelaynum
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *mRelaySidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "forrelaynum",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int mRelaySidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'f' && strcmp(fieldName, "forrelaynum") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRelaySidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_forrelaynum
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **mRelaySidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRelaySidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRelaySidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRelaySidelobe *pp = (mRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mRelaySidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelaySidelobe *pp = (mRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRelaySidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRelaySidelobe *pp = (mRelaySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_forrelaynum: return ulong2string(pp->getForrelaynum());
        default: return "";
    }
}

bool mRelaySidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRelaySidelobe *pp = (mRelaySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_forrelaynum: pp->setForrelaynum(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRelaySidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRelaySidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRelaySidelobe *pp = (mRelaySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(mRReplySidelobe)

mRReplySidelobe::mRReplySidelobe() : ::frameCtrl()
{
}

mRReplySidelobe::mRReplySidelobe(const mRReplySidelobe& other) : ::frameCtrl(other)
{
    copy(other);
}

mRReplySidelobe::~mRReplySidelobe()
{
}

mRReplySidelobe& mRReplySidelobe::operator=(const mRReplySidelobe& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void mRReplySidelobe::copy(const mRReplySidelobe& other)
{
    this->state = other.state;
    this->nodeId = other.nodeId;
    this->innum = other.innum;
    this->inspace = other.inspace;
    this->frequency = other.frequency;
}

void mRReplySidelobe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->state);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->innum);
    doParsimPacking(b,this->inspace);
    doParsimPacking(b,this->frequency);
}

void mRReplySidelobe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->state);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->innum);
    doParsimUnpacking(b,this->inspace);
    doParsimUnpacking(b,this->frequency);
}

uint8_t mRReplySidelobe::getState() const
{
    return this->state;
}

void mRReplySidelobe::setState(uint8_t state)
{
    handleChange();
    this->state = state;
}

uint8_t mRReplySidelobe::getNodeId() const
{
    return this->nodeId;
}

void mRReplySidelobe::setNodeId(uint8_t nodeId)
{
    handleChange();
    this->nodeId = nodeId;
}

uint8_t mRReplySidelobe::getInnum() const
{
    return this->innum;
}

void mRReplySidelobe::setInnum(uint8_t innum)
{
    handleChange();
    this->innum = innum;
}

uint8_t mRReplySidelobe::getInspace() const
{
    return this->inspace;
}

void mRReplySidelobe::setInspace(uint8_t inspace)
{
    handleChange();
    this->inspace = inspace;
}

uint8_t mRReplySidelobe::getFrequency() const
{
    return this->frequency;
}

void mRReplySidelobe::setFrequency(uint8_t frequency)
{
    handleChange();
    this->frequency = frequency;
}

class mRReplySidelobeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_state,
        FIELD_nodeId,
        FIELD_innum,
        FIELD_inspace,
        FIELD_frequency,
    };
  public:
    mRReplySidelobeDescriptor();
    virtual ~mRReplySidelobeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(mRReplySidelobeDescriptor)

mRReplySidelobeDescriptor::mRReplySidelobeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(mRReplySidelobe)), "frameCtrl")
{
    propertynames = nullptr;
}

mRReplySidelobeDescriptor::~mRReplySidelobeDescriptor()
{
    delete[] propertynames;
}

bool mRReplySidelobeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<mRReplySidelobe *>(obj)!=nullptr;
}

const char **mRReplySidelobeDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *mRReplySidelobeDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int mRReplySidelobeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 5+basedesc->getFieldCount() : 5;
}

unsigned int mRReplySidelobeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_state
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_innum
        FD_ISEDITABLE,    // FIELD_inspace
        FD_ISEDITABLE,    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *mRReplySidelobeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "state",
        "nodeId",
        "innum",
        "inspace",
        "frequency",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int mRReplySidelobeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "state") == 0) return base+0;
    if (fieldName[0] == 'n' && strcmp(fieldName, "nodeId") == 0) return base+1;
    if (fieldName[0] == 'i' && strcmp(fieldName, "innum") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "inspace") == 0) return base+3;
    if (fieldName[0] == 'f' && strcmp(fieldName, "frequency") == 0) return base+4;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *mRReplySidelobeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_state
        "uint8_t",    // FIELD_nodeId
        "uint8_t",    // FIELD_innum
        "uint8_t",    // FIELD_inspace
        "uint8_t",    // FIELD_frequency
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **mRReplySidelobeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *mRReplySidelobeDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int mRReplySidelobeDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    mRReplySidelobe *pp = (mRReplySidelobe *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *mRReplySidelobeDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplySidelobe *pp = (mRReplySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string mRReplySidelobeDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    mRReplySidelobe *pp = (mRReplySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: return ulong2string(pp->getState());
        case FIELD_nodeId: return ulong2string(pp->getNodeId());
        case FIELD_innum: return ulong2string(pp->getInnum());
        case FIELD_inspace: return ulong2string(pp->getInspace());
        case FIELD_frequency: return ulong2string(pp->getFrequency());
        default: return "";
    }
}

bool mRReplySidelobeDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    mRReplySidelobe *pp = (mRReplySidelobe *)object; (void)pp;
    switch (field) {
        case FIELD_state: pp->setState(string2ulong(value)); return true;
        case FIELD_nodeId: pp->setNodeId(string2ulong(value)); return true;
        case FIELD_innum: pp->setInnum(string2ulong(value)); return true;
        case FIELD_inspace: pp->setInspace(string2ulong(value)); return true;
        case FIELD_frequency: pp->setFrequency(string2ulong(value)); return true;
        default: return false;
    }
}

const char *mRReplySidelobeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *mRReplySidelobeDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    mRReplySidelobe *pp = (mRReplySidelobe *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(CN_Block)

CN_Block::CN_Block() : ::inet::FieldsChunk()
{
}

CN_Block::CN_Block(const CN_Block& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

CN_Block::~CN_Block()
{
}

CN_Block& CN_Block::operator=(const CN_Block& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void CN_Block::copy(const CN_Block& other)
{
    this->chId = other.chId;
    this->virtualId = other.virtualId;
    this->realId = other.realId;
    this->CNB_Seq = other.CNB_Seq;
}

void CN_Block::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->chId);
    doParsimPacking(b,this->virtualId);
    doParsimPacking(b,this->realId);
    doParsimPacking(b,this->CNB_Seq);
}

void CN_Block::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->chId);
    doParsimUnpacking(b,this->virtualId);
    doParsimUnpacking(b,this->realId);
    doParsimUnpacking(b,this->CNB_Seq);
}

uint8_t CN_Block::getChId() const
{
    return this->chId;
}

void CN_Block::setChId(uint8_t chId)
{
    handleChange();
    this->chId = chId;
}

uint8_t CN_Block::getVirtualId() const
{
    return this->virtualId;
}

void CN_Block::setVirtualId(uint8_t virtualId)
{
    handleChange();
    this->virtualId = virtualId;
}

uint8_t CN_Block::getRealId() const
{
    return this->realId;
}

void CN_Block::setRealId(uint8_t realId)
{
    handleChange();
    this->realId = realId;
}

uint8_t CN_Block::getCNB_Seq() const
{
    return this->CNB_Seq;
}

void CN_Block::setCNB_Seq(uint8_t CNB_Seq)
{
    handleChange();
    this->CNB_Seq = CNB_Seq;
}

class CN_BlockDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_chId,
        FIELD_virtualId,
        FIELD_realId,
        FIELD_CNB_Seq,
    };
  public:
    CN_BlockDescriptor();
    virtual ~CN_BlockDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(CN_BlockDescriptor)

CN_BlockDescriptor::CN_BlockDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(CN_Block)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

CN_BlockDescriptor::~CN_BlockDescriptor()
{
    delete[] propertynames;
}

bool CN_BlockDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<CN_Block *>(obj)!=nullptr;
}

const char **CN_BlockDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *CN_BlockDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int CN_BlockDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int CN_BlockDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_chId
        FD_ISEDITABLE,    // FIELD_virtualId
        FD_ISEDITABLE,    // FIELD_realId
        FD_ISEDITABLE,    // FIELD_CNB_Seq
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *CN_BlockDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "chId",
        "virtualId",
        "realId",
        "CNB_Seq",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int CN_BlockDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'c' && strcmp(fieldName, "chId") == 0) return base+0;
    if (fieldName[0] == 'v' && strcmp(fieldName, "virtualId") == 0) return base+1;
    if (fieldName[0] == 'r' && strcmp(fieldName, "realId") == 0) return base+2;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CNB_Seq") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *CN_BlockDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_chId
        "uint8_t",    // FIELD_virtualId
        "uint8_t",    // FIELD_realId
        "uint8_t",    // FIELD_CNB_Seq
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **CN_BlockDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *CN_BlockDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int CN_BlockDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    CN_Block *pp = (CN_Block *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *CN_BlockDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CN_Block *pp = (CN_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string CN_BlockDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CN_Block *pp = (CN_Block *)object; (void)pp;
    switch (field) {
        case FIELD_chId: return ulong2string(pp->getChId());
        case FIELD_virtualId: return ulong2string(pp->getVirtualId());
        case FIELD_realId: return ulong2string(pp->getRealId());
        case FIELD_CNB_Seq: return ulong2string(pp->getCNB_Seq());
        default: return "";
    }
}

bool CN_BlockDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    CN_Block *pp = (CN_Block *)object; (void)pp;
    switch (field) {
        case FIELD_chId: pp->setChId(string2ulong(value)); return true;
        case FIELD_virtualId: pp->setVirtualId(string2ulong(value)); return true;
        case FIELD_realId: pp->setRealId(string2ulong(value)); return true;
        case FIELD_CNB_Seq: pp->setCNB_Seq(string2ulong(value)); return true;
        default: return false;
    }
}

const char *CN_BlockDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *CN_BlockDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    CN_Block *pp = (CN_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(CNFrame)

CNFrame::CNFrame() : ::frameCtrl()
{
}

CNFrame::CNFrame(const CNFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

CNFrame::~CNFrame()
{
    delete [] this->CNB;
}

CNFrame& CNFrame::operator=(const CNFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void CNFrame::copy(const CNFrame& other)
{
    this->CN_Seq = other.CN_Seq;
    this->CN_Cnt = other.CN_Cnt;
    delete [] this->CNB;
    this->CNB = (other.CNB_arraysize==0) ? nullptr : new CN_Block[other.CNB_arraysize];
    CNB_arraysize = other.CNB_arraysize;
    for (size_t i = 0; i < CNB_arraysize; i++) {
        this->CNB[i] = other.CNB[i];
    }
}

void CNFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->CN_Seq);
    doParsimPacking(b,this->CN_Cnt);
    b->pack(CNB_arraysize);
    doParsimArrayPacking(b,this->CNB,CNB_arraysize);
}

void CNFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->CN_Seq);
    doParsimUnpacking(b,this->CN_Cnt);
    delete [] this->CNB;
    b->unpack(CNB_arraysize);
    if (CNB_arraysize == 0) {
        this->CNB = nullptr;
    } else {
        this->CNB = new CN_Block[CNB_arraysize];
        doParsimArrayUnpacking(b,this->CNB,CNB_arraysize);
    }
}

uint8_t CNFrame::getCN_Seq() const
{
    return this->CN_Seq;
}

void CNFrame::setCN_Seq(uint8_t CN_Seq)
{
    handleChange();
    this->CN_Seq = CN_Seq;
}

uint8_t CNFrame::getCN_Cnt() const
{
    return this->CN_Cnt;
}

void CNFrame::setCN_Cnt(uint8_t CN_Cnt)
{
    handleChange();
    this->CN_Cnt = CN_Cnt;
}

size_t CNFrame::getCNBArraySize() const
{
    return CNB_arraysize;
}

const CN_Block& CNFrame::getCNB(size_t k) const
{
    if (k >= CNB_arraysize) throw omnetpp::cRuntimeError("Array of size CNB_arraysize indexed by %lu", (unsigned long)k);
    return this->CNB[k];
}

void CNFrame::setCNBSize(size_t newSize)
{
    handleChange();
    CN_Block *CNB2 = (newSize==0) ? nullptr : new CN_Block[newSize];
    size_t minSize = CNB_arraysize < newSize ? CNB_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        CNB2[i] = this->CNB[i];
    delete [] this->CNB;
    this->CNB = CNB2;
    CNB_arraysize = newSize;
}

void CNFrame::setCNB(size_t k, const CN_Block& CNB)
{
    if (k >= CNB_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    this->CNB[k] = CNB;
}

void CNFrame::insertCNB(size_t k, const CN_Block& CNB)
{
    handleChange();
    if (k > CNB_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    size_t newSize = CNB_arraysize + 1;
    CN_Block *CNB2 = new CN_Block[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        CNB2[i] = this->CNB[i];
    CNB2[k] = CNB;
    for (i = k + 1; i < newSize; i++)
        CNB2[i] = this->CNB[i-1];
    delete [] this->CNB;
    this->CNB = CNB2;
    CNB_arraysize = newSize;
}

void CNFrame::insertCNB(const CN_Block& CNB)
{
    insertCNB(CNB_arraysize, CNB);
}

void CNFrame::eraseCNB(size_t k)
{
    if (k >= CNB_arraysize) throw omnetpp::cRuntimeError("Array of size  indexed by %lu", (unsigned long)k);
    handleChange();
    size_t newSize = CNB_arraysize - 1;
    CN_Block *CNB2 = (newSize == 0) ? nullptr : new CN_Block[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        CNB2[i] = this->CNB[i];
    for (i = k; i < newSize; i++)
        CNB2[i] = this->CNB[i+1];
    delete [] this->CNB;
    this->CNB = CNB2;
    CNB_arraysize = newSize;
}

class CNFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_CN_Seq,
        FIELD_CN_Cnt,
        FIELD_CNB,
    };
  public:
    CNFrameDescriptor();
    virtual ~CNFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(CNFrameDescriptor)

CNFrameDescriptor::CNFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(CNFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

CNFrameDescriptor::~CNFrameDescriptor()
{
    delete[] propertynames;
}

bool CNFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<CNFrame *>(obj)!=nullptr;
}

const char **CNFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *CNFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int CNFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 3+basedesc->getFieldCount() : 3;
}

unsigned int CNFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_CN_Seq
        FD_ISEDITABLE,    // FIELD_CN_Cnt
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_CNB
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *CNFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "CN_Seq",
        "CN_Cnt",
        "CNB",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int CNFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CN_Seq") == 0) return base+0;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CN_Cnt") == 0) return base+1;
    if (fieldName[0] == 'C' && strcmp(fieldName, "CNB") == 0) return base+2;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *CNFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_CN_Seq
        "uint8_t",    // FIELD_CN_Cnt
        "CN_Block",    // FIELD_CNB
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **CNFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_CNB: {
            static const char *names[] = { "sizeSetter",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *CNFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_CNB:
            if (!strcmp(propertyname, "sizeSetter")) return "setCNBSize";
            return nullptr;
        default: return nullptr;
    }
}

int CNFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    CNFrame *pp = (CNFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CNB: return pp->getCNBArraySize();
        default: return 0;
    }
}

const char *CNFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CNFrame *pp = (CNFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string CNFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    CNFrame *pp = (CNFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CN_Seq: return ulong2string(pp->getCN_Seq());
        case FIELD_CN_Cnt: return ulong2string(pp->getCN_Cnt());
        case FIELD_CNB: {std::stringstream out; out << pp->getCNB(i); return out.str();}
        default: return "";
    }
}

bool CNFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    CNFrame *pp = (CNFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CN_Seq: pp->setCN_Seq(string2ulong(value)); return true;
        case FIELD_CN_Cnt: pp->setCN_Cnt(string2ulong(value)); return true;
        default: return false;
    }
}

const char *CNFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_CNB: return omnetpp::opp_typename(typeid(CN_Block));
        default: return nullptr;
    };
}

void *CNFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    CNFrame *pp = (CNFrame *)object; (void)pp;
    switch (field) {
        case FIELD_CNB: return toVoidPtr(&pp->getCNB(i)); break;
        default: return nullptr;
    }
}

Register_Class(ICH_NB)

ICH_NB::ICH_NB() : ::inet::FieldsChunk()
{
}

ICH_NB::ICH_NB(const ICH_NB& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

ICH_NB::~ICH_NB()
{
}

ICH_NB& ICH_NB::operator=(const ICH_NB& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void ICH_NB::copy(const ICH_NB& other)
{
    this->NB_Id = other.NB_Id;
    this->NB_Load = other.NB_Load;
    this->createTime = other.createTime;
    this->isValid = other.isValid;
    this->SIR = other.SIR;
    this->energy = other.energy;
}

void ICH_NB::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->NB_Id);
    doParsimPacking(b,this->NB_Load);
    doParsimPacking(b,this->createTime);
    doParsimPacking(b,this->isValid);
    doParsimPacking(b,this->SIR);
    doParsimPacking(b,this->energy);
}

void ICH_NB::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->NB_Id);
    doParsimUnpacking(b,this->NB_Load);
    doParsimUnpacking(b,this->createTime);
    doParsimUnpacking(b,this->isValid);
    doParsimUnpacking(b,this->SIR);
    doParsimUnpacking(b,this->energy);
}

uint8_t ICH_NB::getNB_Id() const
{
    return this->NB_Id;
}

void ICH_NB::setNB_Id(uint8_t NB_Id)
{
    handleChange();
    this->NB_Id = NB_Id;
}

uint8_t ICH_NB::getNB_Load() const
{
    return this->NB_Load;
}

void ICH_NB::setNB_Load(uint8_t NB_Load)
{
    handleChange();
    this->NB_Load = NB_Load;
}

uint8_t ICH_NB::getCreateTime() const
{
    return this->createTime;
}

void ICH_NB::setCreateTime(uint8_t createTime)
{
    handleChange();
    this->createTime = createTime;
}

uint8_t ICH_NB::getIsValid() const
{
    return this->isValid;
}

void ICH_NB::setIsValid(uint8_t isValid)
{
    handleChange();
    this->isValid = isValid;
}

uint16_t ICH_NB::getSIR() const
{
    return this->SIR;
}

void ICH_NB::setSIR(uint16_t SIR)
{
    handleChange();
    this->SIR = SIR;
}

uint16_t ICH_NB::getEnergy() const
{
    return this->energy;
}

void ICH_NB::setEnergy(uint16_t energy)
{
    handleChange();
    this->energy = energy;
}

class ICH_NBDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_NB_Id,
        FIELD_NB_Load,
        FIELD_createTime,
        FIELD_isValid,
        FIELD_SIR,
        FIELD_energy,
    };
  public:
    ICH_NBDescriptor();
    virtual ~ICH_NBDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(ICH_NBDescriptor)

ICH_NBDescriptor::ICH_NBDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(ICH_NB)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

ICH_NBDescriptor::~ICH_NBDescriptor()
{
    delete[] propertynames;
}

bool ICH_NBDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<ICH_NB *>(obj)!=nullptr;
}

const char **ICH_NBDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *ICH_NBDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int ICH_NBDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 6+basedesc->getFieldCount() : 6;
}

unsigned int ICH_NBDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_NB_Id
        FD_ISEDITABLE,    // FIELD_NB_Load
        FD_ISEDITABLE,    // FIELD_createTime
        FD_ISEDITABLE,    // FIELD_isValid
        FD_ISEDITABLE,    // FIELD_SIR
        FD_ISEDITABLE,    // FIELD_energy
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *ICH_NBDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "NB_Id",
        "NB_Load",
        "createTime",
        "isValid",
        "SIR",
        "energy",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int ICH_NBDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'N' && strcmp(fieldName, "NB_Id") == 0) return base+0;
    if (fieldName[0] == 'N' && strcmp(fieldName, "NB_Load") == 0) return base+1;
    if (fieldName[0] == 'c' && strcmp(fieldName, "createTime") == 0) return base+2;
    if (fieldName[0] == 'i' && strcmp(fieldName, "isValid") == 0) return base+3;
    if (fieldName[0] == 'S' && strcmp(fieldName, "SIR") == 0) return base+4;
    if (fieldName[0] == 'e' && strcmp(fieldName, "energy") == 0) return base+5;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *ICH_NBDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_NB_Id
        "uint8_t",    // FIELD_NB_Load
        "uint8_t",    // FIELD_createTime
        "uint8_t",    // FIELD_isValid
        "uint16_t",    // FIELD_SIR
        "uint16_t",    // FIELD_energy
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **ICH_NBDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *ICH_NBDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int ICH_NBDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    ICH_NB *pp = (ICH_NB *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *ICH_NBDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICH_NB *pp = (ICH_NB *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string ICH_NBDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICH_NB *pp = (ICH_NB *)object; (void)pp;
    switch (field) {
        case FIELD_NB_Id: return ulong2string(pp->getNB_Id());
        case FIELD_NB_Load: return ulong2string(pp->getNB_Load());
        case FIELD_createTime: return ulong2string(pp->getCreateTime());
        case FIELD_isValid: return ulong2string(pp->getIsValid());
        case FIELD_SIR: return ulong2string(pp->getSIR());
        case FIELD_energy: return ulong2string(pp->getEnergy());
        default: return "";
    }
}

bool ICH_NBDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    ICH_NB *pp = (ICH_NB *)object; (void)pp;
    switch (field) {
        case FIELD_NB_Id: pp->setNB_Id(string2ulong(value)); return true;
        case FIELD_NB_Load: pp->setNB_Load(string2ulong(value)); return true;
        case FIELD_createTime: pp->setCreateTime(string2ulong(value)); return true;
        case FIELD_isValid: pp->setIsValid(string2ulong(value)); return true;
        case FIELD_SIR: pp->setSIR(string2ulong(value)); return true;
        case FIELD_energy: pp->setEnergy(string2ulong(value)); return true;
        default: return false;
    }
}

const char *ICH_NBDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *ICH_NBDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    ICH_NB *pp = (ICH_NB *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(ICH_Block)

ICH_Block::ICH_Block() : ::inet::FieldsChunk()
{
}

ICH_Block::ICH_Block(const ICH_Block& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

ICH_Block::~ICH_Block()
{
}

ICH_Block& ICH_Block::operator=(const ICH_Block& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void ICH_Block::copy(const ICH_Block& other)
{
    this->Original_ID = other.Original_ID;
    this->ICHBlock_Seq = other.ICHBlock_Seq;
    this->Nb_Cnt = other.Nb_Cnt;
    for (size_t i = 0; i < 16; i++) {
        this->NB_BL[i] = other.NB_BL[i];
    }
}

void ICH_Block::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->Original_ID);
    doParsimPacking(b,this->ICHBlock_Seq);
    doParsimPacking(b,this->Nb_Cnt);
    doParsimArrayPacking(b,this->NB_BL,16);
}

void ICH_Block::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->Original_ID);
    doParsimUnpacking(b,this->ICHBlock_Seq);
    doParsimUnpacking(b,this->Nb_Cnt);
    doParsimArrayUnpacking(b,this->NB_BL,16);
}

uint8_t ICH_Block::getOriginal_ID() const
{
    return this->Original_ID;
}

void ICH_Block::setOriginal_ID(uint8_t Original_ID)
{
    handleChange();
    this->Original_ID = Original_ID;
}

uint16_t ICH_Block::getICHBlock_Seq() const
{
    return this->ICHBlock_Seq;
}

void ICH_Block::setICHBlock_Seq(uint16_t ICHBlock_Seq)
{
    handleChange();
    this->ICHBlock_Seq = ICHBlock_Seq;
}

uint8_t ICH_Block::getNb_Cnt() const
{
    return this->Nb_Cnt;
}

void ICH_Block::setNb_Cnt(uint8_t Nb_Cnt)
{
    handleChange();
    this->Nb_Cnt = Nb_Cnt;
}

size_t ICH_Block::getNB_BLArraySize() const
{
    return 16;
}

const ICH_NB& ICH_Block::getNB_BL(size_t k) const
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    return this->NB_BL[k];
}

void ICH_Block::setNB_BL(size_t k, const ICH_NB& NB_BL)
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    handleChange();
    this->NB_BL[k] = NB_BL;
}

class ICH_BlockDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_Original_ID,
        FIELD_ICHBlock_Seq,
        FIELD_Nb_Cnt,
        FIELD_NB_BL,
    };
  public:
    ICH_BlockDescriptor();
    virtual ~ICH_BlockDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(ICH_BlockDescriptor)

ICH_BlockDescriptor::ICH_BlockDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(ICH_Block)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

ICH_BlockDescriptor::~ICH_BlockDescriptor()
{
    delete[] propertynames;
}

bool ICH_BlockDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<ICH_Block *>(obj)!=nullptr;
}

const char **ICH_BlockDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *ICH_BlockDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int ICH_BlockDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 4+basedesc->getFieldCount() : 4;
}

unsigned int ICH_BlockDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_Original_ID
        FD_ISEDITABLE,    // FIELD_ICHBlock_Seq
        FD_ISEDITABLE,    // FIELD_Nb_Cnt
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_NB_BL
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *ICH_BlockDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "Original_ID",
        "ICHBlock_Seq",
        "Nb_Cnt",
        "NB_BL",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int ICH_BlockDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'O' && strcmp(fieldName, "Original_ID") == 0) return base+0;
    if (fieldName[0] == 'I' && strcmp(fieldName, "ICHBlock_Seq") == 0) return base+1;
    if (fieldName[0] == 'N' && strcmp(fieldName, "Nb_Cnt") == 0) return base+2;
    if (fieldName[0] == 'N' && strcmp(fieldName, "NB_BL") == 0) return base+3;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *ICH_BlockDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_Original_ID
        "uint16_t",    // FIELD_ICHBlock_Seq
        "uint8_t",    // FIELD_Nb_Cnt
        "ICH_NB",    // FIELD_NB_BL
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **ICH_BlockDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *ICH_BlockDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int ICH_BlockDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    ICH_Block *pp = (ICH_Block *)object; (void)pp;
    switch (field) {
        case FIELD_NB_BL: return 16;
        default: return 0;
    }
}

const char *ICH_BlockDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICH_Block *pp = (ICH_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string ICH_BlockDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICH_Block *pp = (ICH_Block *)object; (void)pp;
    switch (field) {
        case FIELD_Original_ID: return ulong2string(pp->getOriginal_ID());
        case FIELD_ICHBlock_Seq: return ulong2string(pp->getICHBlock_Seq());
        case FIELD_Nb_Cnt: return ulong2string(pp->getNb_Cnt());
        case FIELD_NB_BL: {std::stringstream out; out << pp->getNB_BL(i); return out.str();}
        default: return "";
    }
}

bool ICH_BlockDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    ICH_Block *pp = (ICH_Block *)object; (void)pp;
    switch (field) {
        case FIELD_Original_ID: pp->setOriginal_ID(string2ulong(value)); return true;
        case FIELD_ICHBlock_Seq: pp->setICHBlock_Seq(string2ulong(value)); return true;
        case FIELD_Nb_Cnt: pp->setNb_Cnt(string2ulong(value)); return true;
        default: return false;
    }
}

const char *ICH_BlockDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_NB_BL: return omnetpp::opp_typename(typeid(ICH_NB));
        default: return nullptr;
    };
}

void *ICH_BlockDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    ICH_Block *pp = (ICH_Block *)object; (void)pp;
    switch (field) {
        case FIELD_NB_BL: return toVoidPtr(&pp->getNB_BL(i)); break;
        default: return nullptr;
    }
}

Register_Class(ICHFrame)

ICHFrame::ICHFrame() : ::frameCtrl()
{
}

ICHFrame::ICHFrame(const ICHFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

ICHFrame::~ICHFrame()
{
}

ICHFrame& ICHFrame::operator=(const ICHFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void ICHFrame::copy(const ICHFrame& other)
{
    for (size_t i = 0; i < 16; i++) {
        this->ICHB[i] = other.ICHB[i];
    }
}

void ICHFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimArrayPacking(b,this->ICHB,16);
}

void ICHFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimArrayUnpacking(b,this->ICHB,16);
}

size_t ICHFrame::getICHBArraySize() const
{
    return 16;
}

const ICH_Block& ICHFrame::getICHB(size_t k) const
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    return this->ICHB[k];
}

void ICHFrame::setICHB(size_t k, const ICH_Block& ICHB)
{
    if (k >= 16) throw omnetpp::cRuntimeError("Array of size 16 indexed by %lu", (unsigned long)k);
    handleChange();
    this->ICHB[k] = ICHB;
}

class ICHFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_ICHB,
    };
  public:
    ICHFrameDescriptor();
    virtual ~ICHFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(ICHFrameDescriptor)

ICHFrameDescriptor::ICHFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(ICHFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

ICHFrameDescriptor::~ICHFrameDescriptor()
{
    delete[] propertynames;
}

bool ICHFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<ICHFrame *>(obj)!=nullptr;
}

const char **ICHFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *ICHFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int ICHFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int ICHFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_ICHB
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *ICHFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "ICHB",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int ICHFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'I' && strcmp(fieldName, "ICHB") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *ICHFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "ICH_Block",    // FIELD_ICHB
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **ICHFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *ICHFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int ICHFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    ICHFrame *pp = (ICHFrame *)object; (void)pp;
    switch (field) {
        case FIELD_ICHB: return 16;
        default: return 0;
    }
}

const char *ICHFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICHFrame *pp = (ICHFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string ICHFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    ICHFrame *pp = (ICHFrame *)object; (void)pp;
    switch (field) {
        case FIELD_ICHB: {std::stringstream out; out << pp->getICHB(i); return out.str();}
        default: return "";
    }
}

bool ICHFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    ICHFrame *pp = (ICHFrame *)object; (void)pp;
    switch (field) {
        default: return false;
    }
}

const char *ICHFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_ICHB: return omnetpp::opp_typename(typeid(ICH_Block));
        default: return nullptr;
    };
}

void *ICHFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    ICHFrame *pp = (ICHFrame *)object; (void)pp;
    switch (field) {
        case FIELD_ICHB: return toVoidPtr(&pp->getICHB(i)); break;
        default: return nullptr;
    }
}

Register_Class(FRE_Block)

FRE_Block::FRE_Block() : ::inet::FieldsChunk()
{
}

FRE_Block::FRE_Block(const FRE_Block& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

FRE_Block::~FRE_Block()
{
}

FRE_Block& FRE_Block::operator=(const FRE_Block& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void FRE_Block::copy(const FRE_Block& other)
{
    this->Node_Id = other.Node_Id;
    for (size_t i = 0; i < 10; i++) {
        this->Frequency[i] = other.Frequency[i];
    }
}

void FRE_Block::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->Node_Id);
    doParsimArrayPacking(b,this->Frequency,10);
}

void FRE_Block::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->Node_Id);
    doParsimArrayUnpacking(b,this->Frequency,10);
}

uint8_t FRE_Block::getNode_Id() const
{
    return this->Node_Id;
}

void FRE_Block::setNode_Id(uint8_t Node_Id)
{
    handleChange();
    this->Node_Id = Node_Id;
}

size_t FRE_Block::getFrequencyArraySize() const
{
    return 10;
}

uint8_t FRE_Block::getFrequency(size_t k) const
{
    if (k >= 10) throw omnetpp::cRuntimeError("Array of size 10 indexed by %lu", (unsigned long)k);
    return this->Frequency[k];
}

void FRE_Block::setFrequency(size_t k, uint8_t Frequency)
{
    if (k >= 10) throw omnetpp::cRuntimeError("Array of size 10 indexed by %lu", (unsigned long)k);
    handleChange();
    this->Frequency[k] = Frequency;
}

class FRE_BlockDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_Node_Id,
        FIELD_Frequency,
    };
  public:
    FRE_BlockDescriptor();
    virtual ~FRE_BlockDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(FRE_BlockDescriptor)

FRE_BlockDescriptor::FRE_BlockDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(FRE_Block)), "inet::FieldsChunk")
{
    propertynames = nullptr;
}

FRE_BlockDescriptor::~FRE_BlockDescriptor()
{
    delete[] propertynames;
}

bool FRE_BlockDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<FRE_Block *>(obj)!=nullptr;
}

const char **FRE_BlockDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *FRE_BlockDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int FRE_BlockDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int FRE_BlockDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_Node_Id
        FD_ISARRAY | FD_ISEDITABLE,    // FIELD_Frequency
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *FRE_BlockDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "Node_Id",
        "Frequency",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int FRE_BlockDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'N' && strcmp(fieldName, "Node_Id") == 0) return base+0;
    if (fieldName[0] == 'F' && strcmp(fieldName, "Frequency") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *FRE_BlockDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_Node_Id
        "uint8_t",    // FIELD_Frequency
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **FRE_BlockDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *FRE_BlockDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int FRE_BlockDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    FRE_Block *pp = (FRE_Block *)object; (void)pp;
    switch (field) {
        case FIELD_Frequency: return 10;
        default: return 0;
    }
}

const char *FRE_BlockDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    FRE_Block *pp = (FRE_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string FRE_BlockDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    FRE_Block *pp = (FRE_Block *)object; (void)pp;
    switch (field) {
        case FIELD_Node_Id: return ulong2string(pp->getNode_Id());
        case FIELD_Frequency: return ulong2string(pp->getFrequency(i));
        default: return "";
    }
}

bool FRE_BlockDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    FRE_Block *pp = (FRE_Block *)object; (void)pp;
    switch (field) {
        case FIELD_Node_Id: pp->setNode_Id(string2ulong(value)); return true;
        case FIELD_Frequency: pp->setFrequency(i,string2ulong(value)); return true;
        default: return false;
    }
}

const char *FRE_BlockDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *FRE_BlockDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    FRE_Block *pp = (FRE_Block *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

Register_Class(FREFrame)

FREFrame::FREFrame() : ::frameCtrl()
{
}

FREFrame::FREFrame(const FREFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

FREFrame::~FREFrame()
{
}

FREFrame& FREFrame::operator=(const FREFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void FREFrame::copy(const FREFrame& other)
{
    this->FRE_Cnt = other.FRE_Cnt;
    for (size_t i = 0; i < 8; i++) {
        this->FREB[i] = other.FREB[i];
    }
}

void FREFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->FRE_Cnt);
    doParsimArrayPacking(b,this->FREB,8);
}

void FREFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->FRE_Cnt);
    doParsimArrayUnpacking(b,this->FREB,8);
}

uint8_t FREFrame::getFRE_Cnt() const
{
    return this->FRE_Cnt;
}

void FREFrame::setFRE_Cnt(uint8_t FRE_Cnt)
{
    handleChange();
    this->FRE_Cnt = FRE_Cnt;
}

size_t FREFrame::getFREBArraySize() const
{
    return 8;
}

const FRE_Block& FREFrame::getFREB(size_t k) const
{
    if (k >= 8) throw omnetpp::cRuntimeError("Array of size 8 indexed by %lu", (unsigned long)k);
    return this->FREB[k];
}

void FREFrame::setFREB(size_t k, const FRE_Block& FREB)
{
    if (k >= 8) throw omnetpp::cRuntimeError("Array of size 8 indexed by %lu", (unsigned long)k);
    handleChange();
    this->FREB[k] = FREB;
}

class FREFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_FRE_Cnt,
        FIELD_FREB,
    };
  public:
    FREFrameDescriptor();
    virtual ~FREFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(FREFrameDescriptor)

FREFrameDescriptor::FREFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(FREFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

FREFrameDescriptor::~FREFrameDescriptor()
{
    delete[] propertynames;
}

bool FREFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<FREFrame *>(obj)!=nullptr;
}

const char **FREFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *FREFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int FREFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 2+basedesc->getFieldCount() : 2;
}

unsigned int FREFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_FRE_Cnt
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT,    // FIELD_FREB
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *FREFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "FRE_Cnt",
        "FREB",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int FREFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'F' && strcmp(fieldName, "FRE_Cnt") == 0) return base+0;
    if (fieldName[0] == 'F' && strcmp(fieldName, "FREB") == 0) return base+1;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *FREFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_FRE_Cnt
        "FRE_Block",    // FIELD_FREB
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **FREFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *FREFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int FREFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    FREFrame *pp = (FREFrame *)object; (void)pp;
    switch (field) {
        case FIELD_FREB: return 8;
        default: return 0;
    }
}

const char *FREFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    FREFrame *pp = (FREFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string FREFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    FREFrame *pp = (FREFrame *)object; (void)pp;
    switch (field) {
        case FIELD_FRE_Cnt: return ulong2string(pp->getFRE_Cnt());
        case FIELD_FREB: {std::stringstream out; out << pp->getFREB(i); return out.str();}
        default: return "";
    }
}

bool FREFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    FREFrame *pp = (FREFrame *)object; (void)pp;
    switch (field) {
        case FIELD_FRE_Cnt: pp->setFRE_Cnt(string2ulong(value)); return true;
        default: return false;
    }
}

const char *FREFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        case FIELD_FREB: return omnetpp::opp_typename(typeid(FRE_Block));
        default: return nullptr;
    };
}

void *FREFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    FREFrame *pp = (FREFrame *)object; (void)pp;
    switch (field) {
        case FIELD_FREB: return toVoidPtr(&pp->getFREB(i)); break;
        default: return nullptr;
    }
}

Register_Class(InterfereFrame)

InterfereFrame::InterfereFrame() : ::frameCtrl()
{
}

InterfereFrame::InterfereFrame(const InterfereFrame& other) : ::frameCtrl(other)
{
    copy(other);
}

InterfereFrame::~InterfereFrame()
{
}

InterfereFrame& InterfereFrame::operator=(const InterfereFrame& other)
{
    if (this == &other) return *this;
    ::frameCtrl::operator=(other);
    copy(other);
    return *this;
}

void InterfereFrame::copy(const InterfereFrame& other)
{
    this->srcNodeId = other.srcNodeId;
}

void InterfereFrame::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::frameCtrl::parsimPack(b);
    doParsimPacking(b,this->srcNodeId);
}

void InterfereFrame::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::frameCtrl::parsimUnpack(b);
    doParsimUnpacking(b,this->srcNodeId);
}

uint8_t InterfereFrame::getSrcNodeId() const
{
    return this->srcNodeId;
}

void InterfereFrame::setSrcNodeId(uint8_t srcNodeId)
{
    handleChange();
    this->srcNodeId = srcNodeId;
}

class InterfereFrameDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_srcNodeId,
    };
  public:
    InterfereFrameDescriptor();
    virtual ~InterfereFrameDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(InterfereFrameDescriptor)

InterfereFrameDescriptor::InterfereFrameDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(InterfereFrame)), "frameCtrl")
{
    propertynames = nullptr;
}

InterfereFrameDescriptor::~InterfereFrameDescriptor()
{
    delete[] propertynames;
}

bool InterfereFrameDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<InterfereFrame *>(obj)!=nullptr;
}

const char **InterfereFrameDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *InterfereFrameDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int InterfereFrameDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 1+basedesc->getFieldCount() : 1;
}

unsigned int InterfereFrameDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_srcNodeId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *InterfereFrameDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "srcNodeId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int InterfereFrameDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 's' && strcmp(fieldName, "srcNodeId") == 0) return base+0;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *InterfereFrameDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_srcNodeId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **InterfereFrameDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *InterfereFrameDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int InterfereFrameDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    InterfereFrame *pp = (InterfereFrame *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *InterfereFrameDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    InterfereFrame *pp = (InterfereFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string InterfereFrameDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    InterfereFrame *pp = (InterfereFrame *)object; (void)pp;
    switch (field) {
        case FIELD_srcNodeId: return ulong2string(pp->getSrcNodeId());
        default: return "";
    }
}

bool InterfereFrameDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    InterfereFrame *pp = (InterfereFrame *)object; (void)pp;
    switch (field) {
        case FIELD_srcNodeId: pp->setSrcNodeId(string2ulong(value)); return true;
        default: return false;
    }
}

const char *InterfereFrameDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *InterfereFrameDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    InterfereFrame *pp = (InterfereFrame *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

