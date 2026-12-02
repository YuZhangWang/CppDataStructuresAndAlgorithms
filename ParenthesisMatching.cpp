/***********************************
 * @author: YuZhangWang
 * @date: 2021-09-12 22:26:00
 * @link: https://yuzhang.wang/
 ***********************************/

#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
struct OpenBracket
{
    char Character;
    std::size_t Position;
};

enum class MatchStatus
{
    Matched,
    IllegalCharacter,
    UnexpectedClosing,
    MismatchedClosing,
    UnclosedOpening
};

struct MatchResult
{
    MatchStatus Status = MatchStatus::Matched;
    std::size_t Position = 0;
    char EncounteredCharacter = '\0';
    char StackTopCharacter = '\0';
    char ExpectedCharacter = '\0';
};

#ifdef _WIN32
class ConsoleEncodingGuard
{
public:
    ConsoleEncodingGuard()
        : OldOutputCodePage(GetConsoleOutputCP())
        , OldInputCodePage(GetConsoleCP())
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }

    ~ConsoleEncodingGuard()
    {
        if (OldOutputCodePage != 0)
        {
            SetConsoleOutputCP(OldOutputCodePage);
        }
        if (OldInputCodePage != 0)
        {
            SetConsoleCP(OldInputCodePage);
        }
    }

    ConsoleEncodingGuard(const ConsoleEncodingGuard&) = delete;
    ConsoleEncodingGuard& operator=(const ConsoleEncodingGuard&) = delete;

private:
    UINT OldOutputCodePage;
    UINT OldInputCodePage;
};
#endif

bool IsOpeningBracket(char Character)
{
    return Character == '(' || Character == '[' || Character == '{';
}

bool IsClosingBracket(char Character)
{
    return Character == ')' || Character == ']' || Character == '}';
}

char GetOpeningBracket(char ClosingBracket)
{
    switch (ClosingBracket)
    {
    case ')':
        return '(';
    case ']':
        return '[';
    case '}':
        return '{';
    default:
        return '\0';
    }
}

const char* GetBracketName(char Bracket)
{
    switch (Bracket)
    {
    case '(':
    case ')':
        return "圆括号";
    case '[':
    case ']':
        return "方括号";
    case '{':
    case '}':
        return "大括号";
    default:
        return "未知括号";
    }
}

MatchResult CheckBrackets(const std::string& Text, bool StrictBracketOnly)
{
    std::vector<OpenBracket> Stack;
    Stack.reserve(Text.size());

    for (std::size_t Index = 0; Index < Text.size(); ++Index)
    {
        const char CurrentCharacter = Text[Index];
        if (IsOpeningBracket(CurrentCharacter))
        {
            Stack.push_back({CurrentCharacter, Index});
            continue;
        }

        if (IsClosingBracket(CurrentCharacter))
        {
            const char ExpectedOpeningBracket = GetOpeningBracket(CurrentCharacter);
            if (Stack.empty())
            {
                MatchResult Result;
                Result.Status = MatchStatus::UnexpectedClosing;
                Result.Position = Index;
                Result.EncounteredCharacter = CurrentCharacter;
                Result.ExpectedCharacter = ExpectedOpeningBracket;
                return Result;
            }

            if (Stack.back().Character != ExpectedOpeningBracket)
            {
                MatchResult Result;
                Result.Status = MatchStatus::MismatchedClosing;
                Result.Position = Index;
                Result.EncounteredCharacter = CurrentCharacter;
                Result.StackTopCharacter = Stack.back().Character;
                Result.ExpectedCharacter = ExpectedOpeningBracket;
                return Result;
            }

            Stack.pop_back();
            continue;
        }

        if (StrictBracketOnly && !std::isspace(static_cast<unsigned char>(CurrentCharacter)))
        {
            MatchResult Result;
            Result.Status = MatchStatus::IllegalCharacter;
            Result.Position = Index;
            Result.EncounteredCharacter = CurrentCharacter;
            return Result;
        }
    }

    if (!Stack.empty())
    {
        MatchResult Result;
        Result.Status = MatchStatus::UnclosedOpening;
        Result.Position = Stack.back().Position;
        Result.StackTopCharacter = Stack.back().Character;
        return Result;
    }

    return MatchResult{};
}

void PrintMatchResult(const MatchResult& Result)
{
    switch (Result.Status)
    {
    case MatchStatus::Matched:
        std::cout << "括号匹配。\n";
        break;
    case MatchStatus::IllegalCharacter:
        std::cout << "位置 " << Result.Position + 1 << "：出现非法字符 ";
        if (std::isprint(static_cast<unsigned char>(Result.EncounteredCharacter)))
        {
            std::cout << '\'' << Result.EncounteredCharacter << '\'';
        }
        else
        {
            std::cout << "（非可打印字符）";
        }
        std::cout << "。当前只允许空白和 ()[]{}。\n";
        break;
    case MatchStatus::UnexpectedClosing:
        std::cout << "位置 " << Result.Position + 1 << "：遇到 '" << Result.EncounteredCharacter << "'（"
                  << GetBracketName(Result.EncounteredCharacter) << "），但此时栈为空，缺少与其配对的 '"
                  << Result.ExpectedCharacter << "'。\n";
        break;
    case MatchStatus::MismatchedClosing:
        std::cout << "位置 " << Result.Position + 1 << "：遇到 '" << Result.EncounteredCharacter << "'（"
                  << GetBracketName(Result.EncounteredCharacter) << "），但栈顶是 '" << Result.StackTopCharacter
                  << "'（" << GetBracketName(Result.StackTopCharacter) << "）。这里应闭合 '" << Result.StackTopCharacter
                  << "'，而不是 '" << Result.EncounteredCharacter << "'。\n";
        break;
    case MatchStatus::UnclosedOpening:
        std::cout << "输入结束时，'" << Result.StackTopCharacter << "'（" << GetBracketName(Result.StackTopCharacter)
                  << "，位置 " << Result.Position + 1 << "）仍未闭合。\n";
        break;
    }
}

bool ReadLine(std::string& Line)
{
    if (!std::getline(std::cin, Line))
    {
        return false;
    }
    if (!Line.empty() && Line.back() == '\r')
    {
        Line.pop_back();
    }
    return true;
}

bool AskContinue()
{
    while (true)
    {
        std::cout << "是否继续进行匹配？请输入 Y 或 N：\n";
        std::string Answer;
        if (!ReadLine(Answer))
        {
            return false;
        }

        for (const char Character : Answer)
        {
            if (std::isspace(static_cast<unsigned char>(Character)))
            {
                continue;
            }
            const char Choice = static_cast<char>(std::toupper(static_cast<unsigned char>(Character)));
            if (Choice == 'Y')
            {
                return true;
            }
            if (Choice == 'N')
            {
                return false;
            }
            break;
        }
        std::cout << "无效选择，请输入 Y 或 N。\n";
    }
}
}  // namespace

int main()
{
#ifdef _WIN32
    ConsoleEncodingGuard EncodingGuard;
#endif

    try
    {
        while (true)
        {
            std::cout << "请输入括号串或表达式（只检查括号，其他字符忽略）：\n";
            std::string Text;
            if (!ReadLine(Text))
            {
                std::cout << "输入结束，程序退出。\n";
                return 0;
            }

            PrintMatchResult(CheckBrackets(Text, false));
            if (!AskContinue())
            {
                return 0;
            }
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cout << "内存分配失败，程序退出。\n";
        return 1;
    }
}
