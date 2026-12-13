#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// TU boundary (consolidation review): single original librtmp amf.c
// TU (STT_FILE amf.c; verified nm -S VA run 0x2488a8..0x249afc --
// DecodeInt16..AMF3Prop_Decode contiguous). Bodies here are VA-ordered
// (21 file=-bound rows + EncodeString 0x2489b4 + match-lib rows
// EncodeNamedString 0x248a9c/EncodeNamedNumber 0x248ae0/
// EncodeNamedBoolean 0x248b70/AMF_Reset 0x24921c/AMFProp_Reset
// 0x24924c whose toml rows carry no file= binding, so rebrew counts 21 bound
// rows for the ADDRESS anchors here). Remaining neighbours
// AMF3ReadString 0x248c80..AMF_EncodeEcmaArray 0x248f04,
// AMF_GetProp 0x248fe0.., AMFProp_Dump 0x249080.., AMF3_Decode
// 0x2492b0.., AMF3Prop_Decode 0x2494f0 are match-lib only (no source body
// anywhere) -- do not invent bodies here. Already class-owned;
// project-default -O2 C flags, never merge with -O0/-O2 C++ batches.

typedef struct AVal {
    char *av_val;
    int av_len;
} AVal;

typedef enum {
    AMF_NUMBER = 0,
    AMF_BOOLEAN,
    AMF_STRING,
    AMF_OBJECT,
    AMF_MOVIECLIP,
    AMF_NULL,
    AMF_UNDEFINED,
    AMF_REFERENCE,
    AMF_ECMA_ARRAY,
    AMF_OBJECT_END,
    AMF_STRICT_ARRAY,
    AMF_DATE,
    AMF_LONG_STRING,
    AMF_UNSUPPORTED,
    AMF_RECORDSET,
    AMF_XML_DOC,
    AMF_TYPED_OBJECT,
    AMF_AVMPLUS,
    AMF_INVALID = 0xff
} AMFDataType;

struct AMFObjectProperty;

typedef struct AMFObject {
    int o_num;
    struct AMFObjectProperty *o_props;
} AMFObject;

typedef struct AMFObjectProperty {
    AVal p_name;
    AMFDataType p_type;
    union {
        double p_number;
        AVal p_aval;
        AMFObject p_object;
    } p_vu;
    int16_t p_UTCoffset;
} AMFObjectProperty;

void AMFProp_Reset(AMFObjectProperty *prop);

// ADDRESS: FIRMWAREEXE 0x002488a8
// SYMBOL: AMF_DecodeInt16
unsigned short AMF_DecodeInt16(const char *data)
{
    unsigned char *c = (unsigned char *)data;
    unsigned short val;
    val = (c[0] << 8) | c[1];
    return val;
}

// ADDRESS: FIRMWAREEXE 0x002488b4
// SYMBOL: AMF_DecodeInt24
unsigned int AMF_DecodeInt24(const char *data)
{
    unsigned char *c = (unsigned char *)data;
    unsigned int val;
    val = (c[0] << 16) | (c[1] << 8) | c[2];
    return val;
}

// ADDRESS: FIRMWAREEXE 0x002488c4
// SYMBOL: AMF_DecodeInt32
unsigned int AMF_DecodeInt32(const char *data)
{
    unsigned char *c = (unsigned char *)data;
    unsigned int val;
    val = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
    return val;
}

// ADDRESS: FIRMWAREEXE 0x002488dc
// SYMBOL: AMF_DecodeString
void AMF_DecodeString(const char *data, AVal *bv)
{
    bv->av_len = AMF_DecodeInt16(data);
    bv->av_val = (bv->av_len > 0) ? (char *)data + 2 : NULL;
}

// ADDRESS: FIRMWAREEXE 0x002488f0
// SYMBOL: AMF_DecodeLongString
void AMF_DecodeLongString(const char *data, AVal *bv)
{
    bv->av_len = AMF_DecodeInt32(data);
    bv->av_val = (bv->av_len > 0) ? (char *)data + 4 : NULL;
}

// ADDRESS: FIRMWAREEXE 0x00248918
// SYMBOL: AMF_DecodeNumber
double AMF_DecodeNumber(const char *data)
{
    double dVal;
    unsigned char *ci, *co;
    ci = (unsigned char *)data;
    co = (unsigned char *)&dVal;
    co[0] = ci[7];
    co[1] = ci[6];
    co[2] = ci[5];
    co[3] = ci[4];
    co[4] = ci[3];
    co[5] = ci[2];
    co[6] = ci[1];
    co[7] = ci[0];
    return dVal;
}

// ADDRESS: FIRMWAREEXE 0x00248958
// SYMBOL: AMF_DecodeBoolean
int AMF_DecodeBoolean(const char *data)
{
    return *data != 0;
}

// ADDRESS: FIRMWAREEXE 0x00248964
// SYMBOL: AMF_EncodeInt16
char *AMF_EncodeInt16(char *output, char *outend, short nVal)
{
    if (output + 2 > outend)
        return NULL;

    output[1] = nVal & 0xff;
    output[0] = nVal >> 8;
    return output + 2;
}

// ADDRESS: FIRMWAREEXE 0x00248978
// SYMBOL: AMF_EncodeInt24
char *AMF_EncodeInt24(char *output, char *outend, int nVal)
{
    if (output + 3 > outend)
        return NULL;

    output[2] = nVal & 0xff;
    output[1] = nVal >> 8;
    output[0] = nVal >> 16;
    return output + 3;
}

// ADDRESS: FIRMWAREEXE 0x00248994
// SYMBOL: AMF_EncodeInt32
char *AMF_EncodeInt32(char *output, char *outend, int nVal)
{
    if (output + 4 > outend)
        return NULL;

    output[3] = nVal & 0xff;
    output[2] = nVal >> 8;
    output[1] = nVal >> 16;
    output[0] = nVal >> 24;
    return output + 4;
}

// ADDRESS: FIRMWAREEXE 0x002489b4
// SYMBOL: AMF_EncodeString
char *AMF_EncodeString(char *output, char *outend, const AVal *bv)
{
    if ((bv->av_len < 65536 && output + 1 + 2 + bv->av_len > outend) ||
        output + 1 + 4 + bv->av_len > outend)
        return NULL;

    if (bv->av_len < 65536) {
        *output++ = AMF_STRING;
        output = AMF_EncodeInt16(output, outend, bv->av_len);
    } else {
        *output++ = AMF_LONG_STRING;
        output = AMF_EncodeInt32(output, outend, bv->av_len);
    }
    memcpy(output, bv->av_val, bv->av_len);
    output += bv->av_len;

    return output;
}

// ADDRESS: FIRMWAREEXE 0x00248a2c
// SYMBOL: AMF_EncodeNumber
char *AMF_EncodeNumber(char *output, char *outend, double dVal)
{
    if (output + 1 + 8 > outend)
        return NULL;

    *output++ = AMF_NUMBER;

    {
        unsigned char *ci, *co;
        ci = (unsigned char *)&dVal;
        co = (unsigned char *)output;
        co[0] = ci[7];
        co[1] = ci[6];
        co[2] = ci[5];
        co[3] = ci[4];
        co[4] = ci[3];
        co[5] = ci[2];
        co[6] = ci[1];
        co[7] = ci[0];
    }

    return output + 8;
}

// ADDRESS: FIRMWAREEXE 0x00248a7c
// SYMBOL: AMF_EncodeBoolean
char *AMF_EncodeBoolean(char *output, char *outend, int bVal)
{
    if (output + 2 > outend)
        return NULL;

    *output++ = 0x01;
    *output++ = bVal ? 0x01 : 0x00;
    return output;
}

// ADDRESS: FIRMWAREEXE 0x00248a9c
// SYMBOL: AMF_EncodeNamedString
char *AMF_EncodeNamedString(char *output, char *outend, const AVal *name, const AVal *value)
{
    char *p = output;
    if (p + 2 + name->av_len > outend)
        return NULL;
    p = AMF_EncodeInt16(p, outend, name->av_len);
    memcpy(p, name->av_val, name->av_len);
    return AMF_EncodeString(p + name->av_len, outend, value);
}

// ADDRESS: FIRMWAREEXE 0x00248ae0
// SYMBOL: AMF_EncodeNamedNumber
char *AMF_EncodeNamedNumber(char *output, char *outend, const AVal *name, double dVal)
{
    char *p = output;
    if (p + 2 + name->av_len > outend)
        return NULL;
    p = AMF_EncodeInt16(p, outend, name->av_len);
    memcpy(p, name->av_val, name->av_len);
    return AMF_EncodeNumber(p + name->av_len, outend, dVal);
}

// ADDRESS: FIRMWAREEXE 0x00248b70
// SYMBOL: AMF_EncodeNamedBoolean
char *AMF_EncodeNamedBoolean(char *output, char *outend, const AVal *name, int bval)
{
    char *p = output;
    if (p + 2 + name->av_len > outend)
        return NULL;
    p = AMF_EncodeInt16(p, outend, name->av_len);
    memcpy(p, name->av_val, name->av_len);
    return AMF_EncodeBoolean(p + name->av_len, outend, bval);
}

// ADDRESS: FIRMWAREEXE 0x00248bbc
// SYMBOL: AMFProp_GetName
void AMFProp_GetName(AMFObjectProperty *prop, AVal *name)
{
    *name = prop->p_name;
}

// ADDRESS: FIRMWAREEXE 0x00248bc8
// SYMBOL: AMFProp_SetName
void AMFProp_SetName(AMFObjectProperty *prop, AVal *name)
{
    prop->p_name = *name;
}

// ADDRESS: FIRMWAREEXE 0x00248bd4
// SYMBOL: AMFProp_GetType
AMFDataType AMFProp_GetType(AMFObjectProperty *prop)
{
    return prop->p_type;
}

// ADDRESS: FIRMWAREEXE 0x00248bd8
// SYMBOL: AMFProp_GetNumber
double AMFProp_GetNumber(AMFObjectProperty *prop)
{
    return prop->p_vu.p_number;
}

// ADDRESS: FIRMWAREEXE 0x00248bf8
// SYMBOL: AMFProp_GetString
void AMFProp_GetString(AMFObjectProperty *prop, AVal *str)
{
    if (prop->p_type == AMF_STRING) {
        *str = prop->p_vu.p_aval;
    } else {
        str->av_val = NULL;
        str->av_len = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00248c14
// SYMBOL: AMFProp_GetObject
void AMFProp_GetObject(AMFObjectProperty *prop, AMFObject *obj)
{
    if (prop->p_type == AMF_OBJECT) {
        *obj = prop->p_vu.p_object;
    } else {
        obj->o_num = 0;
        obj->o_props = NULL;
    }
}

// ADDRESS: FIRMWAREEXE 0x00248c30
// SYMBOL: AMFProp_IsValid
int AMFProp_IsValid(AMFObjectProperty *prop)
{
    return prop->p_type != AMF_INVALID;
}

// ADDRESS: FIRMWAREEXE 0x00248c3c
// SYMBOL: AMF3ReadInteger
int AMF3ReadInteger(const char *data, int32_t *valp)
{
    int i = 0;
    int32_t val = 0;

    while (i <= 2) {
        if (data[i] & 0x80) {
            val <<= 7;
            val |= (data[i] & 0x7f);
            i++;
        } else {
            break;
        }
    }

    if (i > 2) {
        val <<= 8;
        val |= (unsigned char)data[3];
        if (val >= (1 << 28))
            val -= (1 << 29);
    } else {
        val <<= 7;
        val |= (unsigned char)data[i];
    }

    *valp = val;
    return i > 2 ? 4 : i + 1;
}

// ADDRESS: FIRMWAREEXE 0x00248fdc
// SYMBOL: AMF_CountProp
int AMF_CountProp(AMFObject *obj)
{
    return obj->o_num;
}

// ADDRESS: FIRMWAREEXE 0x0024921c
// SYMBOL: AMF_Reset
void AMF_Reset(AMFObject *obj)
{
    int n;
    for (n = 0; n < obj->o_num; n++)
        AMFProp_Reset(&obj->o_props[n]);
    free(obj->o_props);
    obj->o_props = NULL;
    obj->o_num = 0;
}

// ADDRESS: FIRMWAREEXE 0x0024924c
// SYMBOL: AMFProp_Reset
void AMFProp_Reset(AMFObjectProperty *prop)
{
    if (prop->p_type == AMF_OBJECT || prop->p_type == AMF_ECMA_ARRAY || prop->p_type == AMF_STRICT_ARRAY)
        AMF_Reset(&prop->p_vu.p_object);
    else {
        prop->p_vu.p_aval.av_len = 0;
        prop->p_vu.p_aval.av_val = NULL;
    }
    prop->p_type = AMF_INVALID;
}
