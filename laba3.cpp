#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using Text = std::vector<char>;
using Words = std::vector<Text>;
using Index = std::size_t;
using Positions = std::vector<Index>;

// Проверка и преобразование символов вручную
bool lower(char c) { return c >= 'a' && c <= 'z'; }
bool upper(char c) { return c >= 'A' && c <= 'Z'; }
bool letter(char c) { return lower(c) || upper(c); }
bool digit(char c) { return c >= '0' && c <= '9'; }

bool space(char c) {
    return c == ' ' || (c >= '\t' && c <= '\r');
}

bool punctuation(char c) {
    return c >= '!' && c <= '~' && !letter(c) && !digit(c);
}

char toLower(char c) {
    return upper(c) ? char(c - 'A' + 'a') : c;
}

char toUpper(char c) {
    return lower(c) ? char(c - 'a' + 'A') : c;
}

// Чтение строки произвольной длины включая пробелы
bool readLine(std::istream& in, Text& out) {
    out.clear();
    char c;

    while (in.get(c)) {
        if (c == '\n') break;
        out.push_back(c);
    }

    bool read = bool(in) || !out.empty();
    if (!out.empty() && out.back() == '\r') out.pop_back();
    return read;
}

void print(const Text& text) {
    for (char c : text) std::cout.put(c);
}

void printWords(const Words& words) {
    if (words.empty()) std::cout << "(нет слов)";

    for (Index i = 0; i < words.size(); ++i) {
        if (i > 0) std::cout << ' ';
        print(words[i]);
    }
    std::cout << '\n';
}


bool parse(const Text& input, Words& words, Text& edited) {
    Index i = 0;
    bool gap = false;

    while (i < input.size()) {
        char c = input[i];

        if (space(c)) {
            gap = true;
            ++i;
        } else if (letter(c) || digit(c)) {
            Text word;

            while (i < input.size() && (letter(input[i]) || digit(input[i]))) {
                word.push_back(input[i++]);
                if (word.size() > 10) return false;
            }

            if (words.size() == 50) return false;
            words.push_back(word);

            if (lower(word[0])) {
                word[0] = toUpper(word[0]);
                for (Index k = 1; k < word.size(); ++k)
                    word[k] = toLower(word[k]);
            }

            if (gap && !edited.empty()) edited.push_back(' ');
            for (char ch : word) edited.push_back(ch);
            gap = false;
        } else if (punctuation(c)) {

            Index dots = 0;
            bool ellipsis = false;

            while (i < input.size() && punctuation(input[i])) {
                dots = input[i++] == '.' ? dots + 1 : 0;
                if (dots == 3) ellipsis = true;
            }

            if (ellipsis) {
                for (int k = 0; k < 3; ++k) edited.push_back('.');
            } else {
                edited.push_back(c);
            }
            gap = false;
        } else {
            return false;
        }
    }

    Index end = input.size();
    while (end > 0 && space(input[end - 1])) --end;
    return !words.empty() && end > 0 && input[end - 1] == '.';
}

// Лексикографическое сравнение без учёта регистра
int compare(const Text& a, const Text& b) {
    for (Index i = 0; i < a.size() && i < b.size(); ++i) {
        int difference = toLower(a[i]) - toLower(b[i]);
        if (difference != 0) return difference;
    }

    if (a.size() == b.size()) return 0;
    return a.size() < b.size() ? -1 : 1;
}

// Задания на выборку слов
void selections(const Words& words) {
    Words reversed, sorted = words;
    Words letters, numbers, mixed, repeats, firstRepeats;

    for (Index i = words.size(); i > 0; --i)
        reversed.push_back(words[i - 1]);

    // Сортировка вставками.
    for (Index i = 1; i < sorted.size(); ++i) {
        Text value = sorted[i];
        Index j = i;

        while (j > 0 && compare(value, sorted[j - 1]) < 0) {
            sorted[j] = sorted[j - 1];
            --j;
        }
        sorted[j] = value;
    }

    for (const Text& word : words) {
        int count[26]{};
        bool hasDigit = false;
        bool hasLetter = false;
        bool repeated = false;
        char firstLetter = 0;

        for (char c : word) {
            if (digit(c)) {
                hasDigit = true;
            } else {
                hasLetter = true;
                if (!firstLetter) firstLetter = toLower(c);
                if (++count[toLower(c) - 'a'] > 1) repeated = true;
            }
        }

        if (!hasDigit) letters.push_back(word);
        else if (!hasLetter) numbers.push_back(word);
        else mixed.push_back(word);

        if (repeated) repeats.push_back(word);
        if (firstLetter && count[firstLetter - 'a'] > 1)
            firstRepeats.push_back(word);
    }

    std::cout << "Обратный порядок: ";
    printWords(reversed);

    std::cout << "Алфавитный порядок: ";
    printWords(sorted);

    std::cout << "Без цифр: ";
    printWords(letters);

    std::cout << "С повторяющимися буквами: ";
    printWords(repeats);

    std::cout << "С повтором первой буквы: ";
    printWords(firstRepeats);

    Words groups = letters;
    for (const Text& word : numbers) groups.push_back(word);
    for (const Text& word : mixed) groups.push_back(word);

    std::cout << "Сначала буквы, затем цифры, затем смешанные слова: ";
    printWords(groups);
}

// Задания на преобразование исходных слов
void transformations(const Words& words, const Text& removed) {
    Words capitals, filtered, replaced, shifted;

    for (const Text& word : words) {
        Text cap = word;
        Text kept, mapped, moved;

        for (char& c : cap) {
            if (letter(c)) {
                c = toUpper(c);
                break;
            }
        }

        for (char c : word) {
            bool erase = false;
            for (char r : removed) {
                if (c == r) {
                    erase = true;
                    break;
                }
            }
            if (!erase) kept.push_back(c);

            // 1 -> a, ..., 9 -> i. Для 0 буква в задании не определена.
            if (c >= '1' && c <= '9')
                mapped.push_back(char('a' + c - '1'));
            else
                mapped.push_back(c);

            if (!digit(c)) moved.push_back(c);
        }

        for (char c : word)
            if (digit(c)) moved.push_back(c);

        capitals.push_back(cap);
        if (!kept.empty()) filtered.push_back(kept);
        replaced.push_back(mapped);
        shifted.push_back(moved);
    }

    std::cout << "Первая буква прописная: ";
    printWords(capitals);

    std::cout << "Длины исходных слов:\n";
    for (const Text& word : words) {
        print(word);
        std::cout << " — " << word.size() << '\n';
    }

    std::cout << "После удаления символов: ";
    printWords(filtered);

    std::cout << "После замены цифр буквами: ";
    printWords(replaced);

    std::cout << "Цифры перенесены в конец: ";
    printWords(shifted);

    std::cout << "Слова вертикально:\n";
    for (const Text& word : words) {
        for (char c : word) std::cout << c << '\n';
        std::cout << '\n';
    }

    
    Index columns = words.size() <= 10 ? 2 : 3;
    Index widths[3]{};

    for (Index i = 0; i < words.size(); ++i) {
        Index& width = widths[i % columns];
        if (width < words[i].size()) width = words[i].size();
    }

    std::cout << "Слова по колонкам:\n";
    for (Index i = 0; i < words.size(); ++i) {
        Index col = i % columns;
        if (col > 0) std::cout << "  ";

        for (Index k = words[i].size(); k < widths[col]; ++k)
            std::cout << ' ';

        print(words[i]);

        if (col + 1 == columns || i + 1 == words.size())
            std::cout << '\n';
    }
}

//индивидуальное задание № 2
void uniqueWords(const Words& words) {
    Words result;

    for (const Text& word : words) {
        bool seen = false;

        for (const Text& previous : result) {
            if (compare(word, previous) == 0) {
                seen = true;
                break;
            }
        }

        if (!seen) result.push_back(word);
    }

    std::cout << "Слова без дубликатов: ";
    printWords(result);
}

// 1 Наивный поиск
Positions naive(const Text& text, const Text& pattern) {
    Positions hits;

    for (Index i = 0; i + pattern.size() <= text.size(); ++i) {
        Index j = 0;
        while (j < pattern.size() && text[i + j] == pattern[j]) ++j;
        if (j == pattern.size()) hits.push_back(i);
    }

    return hits;
}

// 2 Кнут-Моррис-Пратт
Positions kmp(const Text& text, const Text& pattern) {
    Positions hits;
    Positions prefix(pattern.size(), 0);


    for (Index i = 1, j = 0; i < pattern.size(); ++i) {
        while (j > 0 && pattern[i] != pattern[j]) j = prefix[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        prefix[i] = j;
    }

    for (Index i = 0, j = 0; i < text.size(); ++i) {
        while (j > 0 && text[i] != pattern[j]) j = prefix[j - 1];
        if (text[i] == pattern[j]) ++j;

        if (j == pattern.size()) {
            hits.push_back(i + 1 - j);
            j = prefix[j - 1];
        }
    }

    return hits;
}

// 3 Бойер-Мур
Positions boyerMoore(const Text& text, const Text& pattern) {
    Index m = pattern.size();
    Positions hits;
    if (m > text.size()) return hits;


    Index last[256]{};
    for (Index i = 0; i < m; ++i)
        last[static_cast<unsigned char>(pattern[i])] = i + 1;

    Positions shift(m + 1, 0), border(m + 1);
    Index i = m, j = m + 1;
    border[i] = j;

    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        --i;
        --j;
        border[i] = j;
    }

    j = border[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }

    for (Index start = 0; start <= text.size() - m;) {
        j = m;
        while (j > 0 && pattern[j - 1] == text[start + j - 1]) --j;

        if (j == 0) {
            hits.push_back(start);
            start += shift[0];
        } else {
            unsigned char c = static_cast<unsigned char>(text[start + j - 1]);
            Index bad = j > last[c] ? j - last[c] : 1;
            start += bad > shift[j] ? bad : shift[j];
        }
    }

    return hits;
}

using Search = Positions (*)(const Text&, const Text&);

const Search algorithms[] = {naive, kmp, boyerMoore};
const char* names[] = {"Наивный", "КМП", "Бойер–Мур"};

double averageTime(Search search, const Text& text, const Text& pattern) {
    using Clock = std::chrono::steady_clock;
    constexpr int runs = 100;
    volatile Index matches = 0;

    auto start = Clock::now();
    for (int i = 0; i < runs; ++i)
        matches = search(text, pattern).size();

    auto elapsed = Clock::now() - start;
    (void)matches;

    return std::chrono::duration<double, std::micro>(elapsed).count() / runs;
}

bool searchTask(const Text& text, const Text& pattern) {
    Positions results[3];

    for (int i = 0; i < 3; ++i) {
        results[i] = algorithms[i](text, pattern);
        std::cout << names[i] << " (позиции с 0):";

        if (results[i].empty()) std::cout << " нет вхождений";
        for (Index pos : results[i]) std::cout << ' ' << pos;
        std::cout << '\n';
    }

    if (results[0] != results[1] || results[0] != results[2]) return false;

    std::cout << "Позиции совпадают. Среднее за 100 запусков, мкс:\n"
              << "Длина текста | Длина образца | Наивный | КМП | Бойер–Мур\n";

    Text other;
    if (pattern.size() == 1) {
        other = Text(2, pattern[0]);
    } else {
        for (Index k = 0; k < pattern.size() / 2; ++k)
            other.push_back(pattern[k]);
    }

    const Text* patterns[] = {&pattern, &other};

    for (int copies : {1, 4, 16}) {
        Text sample;

        for (int i = 0; i < copies; ++i) {
            if (i > 0) sample.push_back(' ');
            for (char c : text) sample.push_back(c);
        }

        for (const Text* p : patterns) {
            std::cout << sample.size() << " | " << p->size();
            for (Search algorithm : algorithms) {
                std::cout << " | " << std::fixed << std::setprecision(3)
                          << averageTime(algorithm, sample, *p);
            }
            std::cout << '\n';
        }
    }

    return true;
}

int main() {
    Text choice, input;

    std::cout << "Источник текста (1 — клавиатура, 2 — файл): ";
    if (!readLine(std::cin, choice) || choice.size() != 1) {
        std::cerr << "Введите 1 или 2.\n";
        return 1;
    }

    if (choice[0] == '1') {
        std::cout << "Введите от 1 до 50 слов с точкой в конце:\n";
        if (!readLine(std::cin, input)) return 1;
    } else if (choice[0] == '2') {
        Text path;
        std::cout << "Путь к файлу: ";
        if (!readLine(std::cin, path)) return 1;
        path.push_back('\0');

        std::ifstream file(path.data());
        if (!file) {
            std::cerr << "Не удалось открыть файл.\n";
            return 1;
        }

        char c;
        while (file.get(c)) input.push_back(c);
        if (!file.eof()) {
            std::cerr << "Ошибка чтения файла.\n";
            return 1;
        }
    } else {
        std::cerr << "Введите 1 или 2.\n";
        return 1;
    }

    Words words;
    Text edited;
    if (!parse(input, words, edited)) {
        std::cerr << "Нужны 1–50 слов по 1–10 латинских букв или цифр, "
                     "разделители ASCII и точка в конце.\n";
        return 1;
    }

    std::cout << "Исправленный текст: ";
    print(edited);
    std::cout << '\n';

    selections(words);

    Text removed;
    std::cout << "Какие символы удалить? Enter — пропустить: ";
    if (!readLine(std::cin, removed)) return 1;
    transformations(words, removed);

    uniqueWords(words);

    Text pattern;
    std::cout << "Введите подстроку для поиска в исходном тексте: ";
    if (!readLine(std::cin, pattern) || pattern.empty()) {
        std::cerr << "Введите непустую подстроку.\n";
        return 1;
    }

    if (!searchTask(input, pattern)) {
        std::cerr << "Результаты алгоритмов различаются.\n";
        return 1;
    }

    return 0;
}