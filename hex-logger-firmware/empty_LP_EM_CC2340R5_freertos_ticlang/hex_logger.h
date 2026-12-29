
#ifndef __HEX_LOGGER_H__
#define __HEX_LOGGER_H__

#include <stdint.h>
#include <string.h>
#include <debug_symbols.h>

#ifndef HEX_LOGGER_BUFFER_SIZE
#define HEX_LOGGER_BUFFER_SIZE      (64U)
#endif /* HEX_LOGGER_BUFFER_SIZE */

#define HEX_LOGGER_LEVEL_INFO           (0U)
#define HEX_LOGGER_LEVEL_WARN           (1U)
#define HEX_LOGGER_LEVEL_ERROR          (2U)
#define HEX_LOGGER_LEVEL_DEBUG          (3U)

struct hex_logger_instance {
    void (*send)(uint8_t* data, size_t size);
    uint8_t* buffer;
    uint8_t length;
};

#define HEX_LOGGER_DEFINE(_name, _send)                                                         \
uint8_t hex_logger_##_name##_buffer[HEX_LOGGER_BUFFER_SIZE];                                    \
                                                                                                \
struct hex_logger_instance hex_logger_##_name = {                                               \
    .send = _send,                                                                              \
    .buffer = hex_logger_##_name##_buffer,                                                      \
};

#define HEX_LOGGER_BUFFER(_name)                                                                \
    ((hex_logger_##_name).buffer)

#define HEX_LOGGER_BUFFER_LENGTH(_name)                                                          \
    ((hex_logger_##_name).length)

#define HEX_LOGGER_SEND_PACKET(_name)                                                  \
    (hex_logger_##_name).send(HEX_LOGGER_BUFFER(_name), HEX_LOGGER_BUFFER_LENGTH(_name))

#define HEX_LOGGER_HEADER(_name, _level, _file, _line, _param)                                  \
do {                                                                                            \
    HEX_LOGGER_BUFFER(_name)[0] = 0xDE;                                                         \
    HEX_LOGGER_BUFFER(_name)[1] = 0xAD;                                                         \
    HEX_LOGGER_BUFFER(_name)[2] = (HEX_LOGGER_LEVEL_##_level);                                  \
    HEX_LOGGER_BUFFER(_name)[3] = (_file >> 8);                                                 \
    HEX_LOGGER_BUFFER(_name)[4] = (_file & 0xFF);                                               \
    HEX_LOGGER_BUFFER(_name)[5] = (_line >> 8);                                                 \
    HEX_LOGGER_BUFFER(_name)[6] = (_line & 0xFF);                                               \
    HEX_LOGGER_BUFFER(_name)[7] = (_param >> 8);                                                \
    HEX_LOGGER_BUFFER(_name)[8] = (_param & 0xFF);                                              \
                                                                                                \
    HEX_LOGGER_BUFFER_LENGTH(_name) = 9;                                                        \
}while(0);

#define HEX_LOGGER_FOOTER(_name)                                                                \
do {                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 0x1A;                           \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = 0xFE;                       \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 2;                                                       \
}while(0);

#define HEX_LOGGER_SEND_U8(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 1;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = (uint8_t)_value;        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 2;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_I8(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 1;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = (uint8_t)_value;        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 2;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_U16(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 2;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint16_t)_value >> 8);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = ((uint16_t)_value & 0xFF);        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 3;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_I16(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 2;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint16_t)_value >> 8);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = ((uint16_t)_value & 0xFF);        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 3;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_U32(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 4;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint32_t)_value >> 24);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = (((uint32_t)_value & 0x00FF0000) >> 16);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 3] = (((uint32_t)_value & 0x0000FF00) >> 8);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 4] = (((uint32_t)_value & 0x000000FF));        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 5;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_I32(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 4;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint32_t)_value >> 24);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = (((uint32_t)_value & 0x00FF0000) >> 16);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 3] = (((uint32_t)_value & 0x0000FF00) >> 8);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 4] = (((uint32_t)_value & 0x000000FF));        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 5;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_U64(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 8;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint64_t)_value >> 56);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = (((uint64_t)_value & 0x00FF000000000000) >> 48);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 3] = (((uint64_t)_value & 0x0000FF0000000000) >> 40);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 4] = (((uint64_t)_value & 0x000000FF00000000) >> 32);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 5] = (((uint64_t)_value & 0x00000000FF000000) >> 24);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 6] = (((uint64_t)_value & 0x0000000000FF0000) >> 16);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 7] = (((uint64_t)_value & 0x000000000000FF00) >> 8);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 8] = (((uint64_t)_value & 0x00000000000000FF));        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 9;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_I64(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = 8;                          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1] = ((uint64_t)_value >> 56);          \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 2] = (((uint64_t)_value & 0x00FF000000000000) >> 48);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 3] = (((uint64_t)_value & 0x0000FF0000000000) >> 40);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 4] = (((uint64_t)_value & 0x000000FF00000000) >> 32);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 5] = (((uint64_t)_value & 0x00000000FF000000) >> 24);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 6] = (((uint64_t)_value & 0x0000000000FF0000) >> 16);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 7] = (((uint64_t)_value & 0x000000000000FF00) >> 8);        \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 8] = (((uint64_t)_value & 0x00000000000000FF));        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += 9;                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_SEND_FLOAT(_name, _level, _file, _param, _value)                         \
do {                                                                                        \
    union u {                                                                               \
        float f;                                                                            \
        uint32_t x;                                                                         \
    };                                                                                      \
                                                                                            \
    union u y = {.f = _value};                                                              \
                                                                                            \
    HEX_LOGGER_SEND_U32(_name, _level, _file, _param, (y.x));                               \
}while(0);

#define HEX_LOGGER_SEND_DOUBLE(_name, _level, _file, _param, _value)                        \
do {                                                                                        \
    union u {                                                                               \
        double d;                                                                            \
        uint64_t x;                                                                         \
    };                                                                                      \
                                                                                            \
    union u y = {.d = _value};                                                              \
                                                                                            \
    HEX_LOGGER_SEND_U64(_name, _level, _file, _param, (y.x));                               \
}while(0);

#define HEX_LOGGER_SEND_STRING(_name, _level, _file, _param, _value)                            \
do {                                                                                        \
    HEX_LOGGER_HEADER(_name, _level, _file, __LINE__, _param);                              \
                                                                                            \
    HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name)] = strlen(_value);             \
    memcpy( &HEX_LOGGER_BUFFER(_name)[HEX_LOGGER_BUFFER_LENGTH(_name) + 1], _value, strlen(_value) );        \
                                                                                            \
    HEX_LOGGER_BUFFER_LENGTH(_name) += (1 + strlen(_value));                                                   \
    HEX_LOGGER_FOOTER(_name);                                                               \
    HEX_LOGGER_SEND_PACKET(_name);                                                          \
}while(0);

#define HEX_LOGGER_DEBUG_SYMBOL_INDEX(_param)   \
    DEBUG_SYMBOL_##_param##_index

#define HEX_LOGGER_DEBUG_SYMBOL_TYPE(_param)    \
    DEBUG_SYMBOL_##_param##_type

#define HEX_LOGGER_DEBRACKET(...) __VA_ARGS__

#define HEX_LOGGER_CONCAT(a, b) HEX_LOGGER_CONCAT_IMPL(a, b)
#define HEX_LOGGER_CONCAT_IMPL(a, b) a##b

#define HEX_LOGGER_SEND(_name, _level, _file, _param, _value) \
    HEX_LOGGER_SEND_IMPL(HEX_LOGGER_DEBUG_SYMBOL_TYPE(_param), \
                         _name, _level, _file, \
                         HEX_LOGGER_DEBUG_SYMBOL_INDEX(_param), _value)

#define HEX_LOGGER_SEND_IMPL(_type, _name, _level, _file, _index, _value) \
    HEX_LOGGER_CONCAT(HEX_LOGGER_SEND_, _type) \
    (_name, _level, _file, _index, _value)

#define HEX_LOGGER_FILE_MARKER(x)                                           \
    const int HEX_LOGGER_FILE_MARKER_##x = x;                               \
    const char* HEX_LOGGER_FILE_MARKER_FILE_NAME_##x = __FILE__;

#endif /* __HEX_LOGGER_H__ */