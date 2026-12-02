/***********************************
 * @author: YuZhangWang
 * @date: 2021/10/3 1:25
 * @link: https://www.yuzhang.wang/
 ***********************************/
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <map>
#include <cstdint>

namespace YuZhangWang
{
enum Tag
{
    BEGIN,
    END,
    INTEGER,
    STRING,
    LSB,
    RSB,
    COMMA,
    COLON,
    EndLine
};

std::map<Tag, std::string> TagToString{{BEGIN, "{"}, {END, "}"}, {LSB, "["}, {RSB, "]"}, {COMMA, ","}, {COLON, ":"}};
std::map<std::string, Tag> StringToTag{{"{", BEGIN}, {"}", END}, {"[", LSB}, {"]", RSB}, {",", COMMA}, {":", COLON}};

class Token
{
public:
    Token(Tag Tag)
        : Tag(Tag)
    {
    }

    virtual ~Token()
    {
    }

    virtual std::string ToString() const
    {
        if (TagToString.count(Tag))
        {
            return TagToString[Tag];
        }
        else
        {
            throw std::runtime_error("Token::get_tag() unknown tag");
        }
    }

    Tag GetTag() const
    {
        return Tag;
    }

    virtual void Print() const
    {
        std::cout << ToString();
    }

protected:
    Tag Tag;
};

// number或者string
class StringToken final : public Token
{
public:
    StringToken(const std::string& Str)
        : Token(STRING)
        , Value(Str)
    {
    }

    std::string ToString() const override
    {
        return "<string:" + Value + ">";
    }

private:
    std::string Value;
};

class Integer final : public Token
{
public:
    Integer(int64_t V)
        : Token(INTEGER)
        , Value(V)
    {
    }

    std::string ToString() const override
    {
        return "<integer:" + std::to_string(Value) + ">";
    }

private:
    int64_t Value;
};

class TokenStream
{
public:
    TokenStream() = default;

    ~TokenStream() = default;

    void Push(Token Tok)
    {
        Tokens.push_back(Tok);
    }

    Token Current()
    {
        if (CurP >= Tokens.size())
            throw std::runtime_error("TokenStream::current out of range");
        return Tokens[CurP];
    }

    void MoveToNext()
    {
        CurP++;
    }

    void Match(Tag Tag)
    {
        auto Cur = Current();
        if (Cur.GetTag() == Tag)
        {
            CurP++;
            return;
        }

        throw std::runtime_error("TokenStream::match syntax error! token not matched");
    }

    void Print()
    {
        for (auto Tok : Tokens)
            Tok.Print();
    }

private:
    std::vector<Token> Tokens;
    int CurP;
};

class Endline : public Token
{
public:
    Endline()
        : Token(EndLine)
    {
    }

    std::string ToString() const override
    {
        return "\n";
    }
};

TokenStream BuildTokenStream(const std::string& Str)
{
    TokenStream TokenStream;
    for (int I = 0; I < Str.size(); I++)
    {
        char Ch = Str[I];
        if (isdigit(Ch))
        {
            long long V = Ch - '0';
            I++;
            while (I < Str.size() && isdigit(Str[I]))
            {
                V *= 10;
                V += Str[I] - '0';
                I++;
            }
            TokenStream.Push(*new Integer(V));
            I--;
            continue;
        }
        if (Ch == '\"')
        {
            std::string V;
            I++;
            while (I < Str.size() && Str[I] != '\"')
            {
                if (Str[I] == '\\')
                {
                    if (I + 1 >= Str.size())
                        throw std::runtime_error("build_token_stream: invalid string");
                    I++;
                    switch (Str[I])
                    {
                    case 'r':
                        V += '\r';
                        break;
                    case 'n':
                        V += '\n';
                        break;
                    case 't':
                        V += '\t';
                        break;
                    case '\\':
                    case '\"':
                    case '\'':
                        V += Str[I];
                        break;
                    default:
                        throw std::runtime_error("build_token_stream: invalid string");
                    }
                }
                else
                    V += Str[I];
                I++;
            }
            TokenStream.Push(*new StringToken(V));
            continue;
        }
        switch (Ch)
        {
        case '[':
        case ']':
        case '{':
        case '}':
        case ':':
        case ',':
            TokenStream.Push(*new Token(StringToTag[std::string(1, Ch)]));
            break;
        case '\r':
        case '\n':
            TokenStream.Push(*new Endline());
            break;
        default:
            break;
        }
    }
    return TokenStream;
}
};  // namespace YuZhangWang

int main()
{
    using namespace std;
    using namespace YuZhangWang;
    auto Ts = BuildTokenStream("{}[][],:");
    Ts.Print();
    return 0;
}
