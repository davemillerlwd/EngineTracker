#pragma once

#include <cstring>
#include <cctype>
#include <string_view>
#include <mutex>
#undef min
#undef max

uint32_t crc32(uint8_t* data, uint32_t size, uint32_t start = 0)
{
    uint32_t    crc;
    static uint32_t s_table[256];
    static std::once_flag crcFlag;

    std::call_once(crcFlag, [&]{
                        for(uint32_t i = 0; i < 256; ++i)
                        {
                            crc = i;
                            for(uint32_t j = 0; j < 8; ++j)
                            {
                                uint32_t mask = (uint32_t)-((int32_t)(crc & 1));
                                crc = (crc >> 1) ^ (0xedb88320 & mask);
                            }
                            s_table[i] = crc;
                        }
                   });

    // calculate the CRC
    crc = ~start;
    for(auto ptr = data ; size > 0 ; --size)
    {
        auto value = *ptr++;
        crc = (crc >> 8) ^ s_table[(crc ^ value) & 0xff];
    }
    return (~crc);
}

template<uint32_t N>
struct fixedbufferstring
{
    char sbuf[N];
    uint32_t m_length;
    uint32_t m_crc;
    bool m_isDirty;

    fixedbufferstring() noexcept
    {
        sbuf[0] = '\0';
        m_length = 0;
        m_crc = 0;
        m_isDirty = true;
    }
    fixedbufferstring(_Printf_format_string_ const char* format, ...)
    {
        va_list vl;
        va_start(vl, format);
        m_length = std::vsnprintf(sbuf, N, format, vl);
        va_end(vl);
        m_crc = 0;
        m_isDirty = true;
    }
    fixedbufferstring(_Printf_format_string_ const char* format, va_list vl)
    {
        m_length = std::vsnprintf(sbuf, N, format, vl);
        m_crc = 0;
        m_isDirty = true;
    }

    fixedbufferstring<N>& operator=(const char* str)
    {
        strcpy(str);
        return *this;
    }

    fixedbufferstring<N>& operator+=(const char* str)
    {
        strcat(str);
        return *this;
    }

    fixedbufferstring<N>& operator+=(const char ch)
    {
        char strbuf[2];
        strbuf[0] = ch;
        strbuf[1] = '\0';
        strcat(strbuf);
        return *this;
    }

    bool operator<(const char* rhs) const
    {
        const char* p = sbuf;
        while(*p != '\0' && *rhs != '\0' && *p == *rhs)
        {
            ++p;
            ++rhs;
        }
        return *p < *rhs;
    }

    template<uint32_t M>
    bool operator<(const fixedbufferstring<M>& rhs) const
    {
        const char* p = sbuf;
        const char* r = rhs.sbuf;
        while(*p != '\0' && *r != '\0' && *p == *r)
        {
            ++p;
            ++r;
        }
        return *p < *r;
    }

    bool operator==(const char* rhs) const
    {
        const char* p = sbuf;
        while(*p != '\0' && *rhs != '\0' && *p == *rhs)
        {
            ++p;
            ++rhs;
        }
        return *p == *rhs;
    }

    template<uint32_t K>
    bool operator==(const fixedbufferstring<K>& rhs) const
    {
        return crc() == rhs.crc();
    }

    uint32_t crc()
    {
        if(m_isDirty)
        {
            m_crc = crc32(static_cast<uint8_t*>(sbuf), length());
            m_isDirty = false;
        }
        return m_crc;
    }

    const char* c_str() const noexcept
    {
        return sbuf;
    }

    bool empty(void) const noexcept
    {
        return sbuf[0] == '\0';
    }

    uint32_t length(void) const noexcept
    {
        return m_length;
    }

    void strcpy(const char* from)
    {
        uint32_t sz;
        for(sz = 0; *from && sz < (N - 1); ++sz)
        {
            sbuf[sz] = *from++;
        }
        sbuf[sz] = '\0';
        m_length = sz;
        m_isDirty = true;
    }

    void strcat(const char* from)
    {
        auto sz = length();
        for(; *from && sz < (N - 1); ++sz)
        {
            sbuf[sz] = *from++;
        }
        sbuf[sz] = '\0';
        m_length = sz;
        m_isDirty = true;
    }

    void strcpy(const std::string_view& from)
    {
        uint32_t sz = 0;
        for(auto ch : from)
        {
            if(sz >= (N - 1))
            {
                break;
            }
            sbuf[sz++] = ch;
        }
        sbuf[sz] = '\0';
        m_length = sz;
        m_isDirty = true;
    }

    void strcat(const std::string_view& from)
    {
        auto sz = length();
        for(auto ch : from)
        {
            if(sz >= (N - 1))
            {
                break;
            }
            sbuf[sz++] = ch;
        }
        sbuf[sz] = '\0';
        m_length = sz;
        m_isDirty = true;
    }

    void tolower(void)
    {
        char* p = sbuf;
        while(*p != '\0')
        {
            *p = std::tolower(*p);
            ++p;
        }
    }

    void toupper(void)
    {
        char* p = sbuf;
        while(*p != '\0')
        {
            *p = std::toupper(*p);
            ++p;
        }
    }

    bool contains(const char* substr)
    {
        if(substr == nullptr)
        {
            return false;
        }
        return (std::strstr(sbuf, substr) != nullptr);
    }

    void sprintf(_Printf_format_string_ const char* format, ...)
    {
        va_list vl;
        va_start(vl, format);
        m_length = vsnprintf(sbuf, N, format, vl);
        va_end(vl);
        m_isDirty = true;
    }

    void sprintfcat(_Printf_format_string_ const char* format, ...)
    {
        uint32_t sz = length();
        va_list vl;
        va_start(vl, format);
        m_length = vsnprintf(sbuf + sz, N, format, vl) + sz;
        va_end(vl);
        m_isDirty = true;
    }

    void vsprintf(_Printf_format_string_ const char* format, va_list vl)
    {
        m_length = vsnprintf(sbuf, N, format, vl);
        m_isDirty = true;
    }

    void vsprintfcat(_Printf_format_string_ const char* format, va_list vl)
    {
        uint32_t sz = length();
        m_length = vsnprintf(sbuf + sz, N, format, vl) + sz;;
        m_isDirty = true;
    }

    void truncate(uint32_t pos)
    {
        if(pos < length())
        {
            sbuf[pos] = '\0';
            m_length = pos;
            m_isDirty = true;
        }
    }

    void clear(void)
    {
        truncate(0);
    }

    void replaceAll(const char from, const char to)
    {
        char* p = sbuf;
        while(*p != '\0')
        {
            if(*p == from)
            {
                *p = to;
            }
            ++p;
        }
        m_isDirty = true;
    }

    void replaceAll(const char from, const char* to)
    {
        char strbuf[2];
        strbuf[0] = from;
        strbuf[1] = '\0';
        replaceAll(strbuf, to);
    }

    void replaceAll(const char* from, const char to)
    {
        char strbuf[2];
        strbuf[0] = to;
        strbuf[1] = '\0';
        replaceAll(from, strbuf);
    }

    void replaceAll(const char* from, const char* to)
    {
        char* p = sbuf;
        uint32_t fromLen = 0;
        uint32_t toLen = 0;
        uint32_t pos = 0;
        for(auto temp = from; *temp != '\0'; ++temp, ++fromLen)
        {
        }
        for(auto temp = to; *temp != '\0'; ++temp, ++toLen)
        {
        }
        while(*p != '\0')
        {
            if(*p == *from)
            {
                const char* f = from;
                char* p2 = p;
                bool match = true;
                ++p2;
                ++f;
                while(*f)
                {
                    if(*p2 != *f)
                    {
                        match = false;
                        break;
                    }
                    ++f;
                    ++p2;
                }
                if(match)
                {
                    const uint32_t maxLen = N - pos;
                    uint32_t len = maxLen;
                    if(fromLen < maxLen)
                    {
                        len -= fromLen;
                    }
                    if(toLen < maxLen && toLen > fromLen)
                    {
                        len = maxLen - toLen;
                    }
                    if(pos + toLen < N && len > 0)
                    {
                        memmove(p + toLen, p + fromLen, len);
                    }
                    sbuf[N - 1] = '\0';
                    std::memcpy(p, to, std::min(toLen, maxLen - 1));
                    p += (toLen - 1);
                    pos += (toLen - 1);
                }
            }
            ++p;
            ++pos;
        }
        p = sbuf;
        m_length = 0;
        while(*p != '\0')
        {
            ++m_length;
            ++p;
        }
        m_isDirty = true;
    }

#if 0
    void setPath(const char* path, bool addTrailingSlash = true)
    {
        uint32_t sz;
        for(sz = 0; *path && sz < (N - 1); ++sz)
        {
            sbuf[sz] = *path++;
        }
        if(addTrailingSlash && sz < (N - 1) && ((sz > 0 && sbuf[sz - 1] != std::filesystem::path::preferred_separator) || sz == 0))
        {
            sbuf[sz] = std::filesystem::path::preferred_separator;
            ++sz;
        }
        sbuf[sz] = '\0';
        m_length = sz;
        m_isDirty = true;
    }
#endif

    void removeTrailingChars(char trailingChar)
    {
        if(!empty())
        {
            uint32_t sz = length() - 1;
            while(sbuf[sz] == trailingChar)
            {
                sbuf[sz] = '\0';
                if(sz == 0)
                {
                    m_length = 0;
                    break;
                }
                else
                {
                    m_isDirty = true;
                    --sz;
                    --m_length;
                }
            }
        }
    }

    void trimWhiteSpace() noexcept
    {
        if(empty())
        {
            return;
        }
        auto len = length();
        char* p = sbuf;
        while(*p != '\0' && std::isspace(*p))
        {
            ++p;
        }
        if(*p == '\0')  // everything was whitespace
        {
            clear();
            return;
        }
        if(p != sbuf)
        {
            auto numCharsToRemove = (p - sbuf);
            len -= numCharsToRemove;
            std::memmove(sbuf, p, len + 1);
            m_length -= numCharsToRemove;
            m_isDirty = true;
        }
        uint32_t sz = len - 1;
        while(std::isspace(sbuf[sz]))
        {
            sbuf[sz] = '\0';
            m_length = sz;
            if(sz == 0)
            {
                break;
            }
            else
            {
                m_isDirty = true;
                --sz;
            }
        }
    }

    bool endsWith(const std::string_view& ending) const noexcept
    {
        if(length() < ending.length())
        {
            return false;
        }
        auto i = length() - 1;
        for(auto iter = ending.rbegin() ; iter != ending.rend() ; ++iter)
        {
            if(*iter != sbuf[i])
            {
                return false;
            }
        }
        return true;
    }

    void forceTrailing(const std::string_view& ending)
    {
        assert(N > ending.length());
        if(endsWith(ending))
        {
            // already ends with this, nothing to do
            return;
        }
        // ensure we have enough space in the buffer.  truncate will do nothing if there's already enough space
        truncate(N - 1 - static_cast<uint32_t>(ending.length()));
        strcat(ending);
    }

    void forceTrailingNewline()
    {
        forceTrailing("\n");
    }
};

using fixedshortstring = fixedbufferstring<512>;
using fixedlongstring = fixedbufferstring<10240>;

inline void dbgPrintf(_Printf_format_string_ const char* format, ...)
{
    va_list vl;
    fixedlongstring buffer;
    va_start(vl, format);
    buffer.vsprintf(format, vl);
    va_end(vl);
    buffer.forceTrailingNewline();

    OutputDebugStringA(buffer.c_str());
}
