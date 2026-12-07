// practice to get the hang of it again
// it's starting to come back

#ifndef PER_HPP
#define PER_HPP

#include <algorithm>
#include <array>
#include <codecvt>
#include <concepts>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

namespace per {

    template <typename S, typename Char = typename S::char_type>
    concept Writable = std::same_as<typename S::char_type, Char> &&
                       requires(S &stream, const Char *buffer, std::streamsize count) {
                           stream.write(buffer, count);
                       };

    template <typename S, typename Char = typename S::char_type>
    concept Readable = std::same_as<typename S::char_type, Char> &&
                       requires(S &stream, Char *buffer, std::streamsize count) {
                           static_cast<bool>(stream.read(buffer, count));
                       };

    template <typename S, typename T>
    concept ScalarData = (std::same_as<typename S::char_type, char> &&
                          std::is_trivially_copyable_v<T> &&
                          !std::is_const_v<T> && !std::is_volatile_v<T>) ||
                         (std::same_as<typename S::char_type, wchar_t> &&
                          std::same_as<T, wchar_t>);

    template <typename S, typename T>
    class Data {
      public:
        static void write(S &file, const T &type)
            requires Writable<S> && ScalarData<S, T>
        {
            if constexpr (std::same_as<typename S::char_type, char>) {
                file.write(reinterpret_cast<const char *>(std::addressof(type)), sizeof(type));
            } else {
                file.write(&type, 1);
            }
        }

        static void read(S &file, T &type)
            requires Readable<S> && ScalarData<S, T>
        {
            if constexpr (std::same_as<typename S::char_type, char>) {
                std::array<char, sizeof(T)> bytes;
                if (file.read(bytes.data(), bytes.size()))
                    std::memcpy(std::addressof(type), bytes.data(), bytes.size());
            } else {
                wchar_t value;
                if (file.read(&value, 1))
                    type = value;
            }
        }
    };

    template <typename S, typename T>
    concept StringStream = (std::same_as<T, std::string> || std::same_as<T, std::wstring>) &&
                           (std::same_as<typename S::char_type, char> ||
                            (std::same_as<typename S::char_type, wchar_t> && std::same_as<T, std::wstring>)) &&
                           requires(S &stream) { stream.setstate(std::ios::failbit); };

    template <typename S, typename T>
    class StringData {
      public:
        static void write(S &file, const T &type)
            requires Writable<S> && StringStream<S, T> &&
                     (std::same_as<typename S::char_type, char> ||
                      requires { file << std::quoted(type); })
        {
            if constexpr (std::same_as<typename S::char_type, char>) {
                    if (!std::in_range<int>(type.size())) {
                    file.setstate(std::ios::failbit);
                    return;
                }
                const auto length = static_cast<int>(type.size());
                Data<S, int>::write(file, length);
                file.write(reinterpret_cast<const char *>(type.data()),
                           static_cast<std::streamsize>(length) * sizeof(typename T::value_type));
            } else {
                file << std::quoted(type);
            }
        }

        static void read(S &file, T &type)
            requires Readable<S> && StringStream<S, T> &&
                     (std::same_as<typename S::char_type, char> ||
                      requires {
                          static_cast<bool>(file.peek() != L'"');
                          static_cast<bool>(file >> std::quoted(type));
                      })
        {
            T value;
            if constexpr (std::same_as<typename S::char_type, char>) {
                int length = 0;
                if (!file.read(reinterpret_cast<char *>(&length), sizeof(length)))
                    return;
                if (length < 0) {
                    file.setstate(std::ios::failbit);
                    return;
                }

                std::array<typename T::value_type, 1024> buffer;
                while (length > 0) {
                    const auto count = std::min(length, static_cast<int>(buffer.size()));
                    if (!file.read(reinterpret_cast<char *>(buffer.data()),
                                   count * sizeof(typename T::value_type)))
                        return;
                    value.append(buffer.data(), count);
                    length -= count;
                }
            } else {
                if (file.peek() != L'"') {
                    file.setstate(std::ios::failbit);
                    return;
                }
                if (!(file >> std::quoted(value)))
                    return;
            }
            type = std::move(value);
        }
    };

    template <typename S>
    concept FileStream = std::default_initializable<S> &&
                         requires(S &stream, const std::string &name, std::ios::openmode mode) {
                             stream.open(name, mode);
                             { stream.is_open() } -> std::convertible_to<bool>;
                             stream.close();
                         } &&
                         (std::same_as<typename S::char_type, char> ||
                          (std::same_as<typename S::char_type, wchar_t> &&
                           requires(S &stream, const std::locale &locale) { stream.imbue(locale); }));

    template <FileStream S, typename T, typename D = Data<S, T>>
        requires requires(S &stream, T &value, const T &input) {
            D::read(stream, value);
            D::write(stream, input);
        }
    class Per {
      public:
        Per(std::string name) : file_name{std::move(name)} {
            load();
        }

        Per(std::string name, const T &initial)
            : file_name{std::move(name)}, type{initial} {
            load();
        }

        Per(const Per &p, const std::string &file_n) : file_name{file_n}, type{p.type} {}
        Per &operator=(const Per &) = delete;
        Per &operator=(Per &&) = delete;
        Per(const Per &) = delete;
        Per(Per &&) = delete;

        Per &operator=(const T &t) {
            type = t;
            return *this;
        }
        Per &operator=(T &&t) {
            type = std::move(t);
            return *this;
        }

        void setFileName(const std::string &fn) {
            file_name = fn;
        }
        std::string getFileName() const { return file_name; }

        void save() {
            S file;
            open(file, std::ios::out | std::ios::binary | std::ios::trunc);
            if (!file.is_open()) {
                std::cerr << "Error could not open: " << file_name << " for output...\n";
                std::exit(EXIT_FAILURE);
            }
            D::write(file, type);
            file.close();
        }

        void load() {
            S file;
            open(file, std::ios::in | std::ios::binary);
            if (file.is_open()) {
                D::read(file, type);
                file.close();
            }
        }

        void set(const T &t) {
            type = t;
        }
        void reset() {
            type = T();
        }
        void clear() {
            reset();
            save();
        }

        ~Per() {
            save();
        }

        T &data() { return type; }
        T &operator*() { return type; }

      private:
        void open(S &file, std::ios::openmode mode) const {
            if constexpr (std::same_as<typename S::char_type, wchar_t>) {
                using Utf8 = std::conditional_t<sizeof(wchar_t) == 2,
                                                std::codecvt_utf8_utf16<wchar_t>, std::codecvt_utf8<wchar_t>>;
                file.imbue(std::locale(std::locale::classic(), new Utf8));
            }
            file.open(file_name, mode);
        }

        std::string file_name;
        T type{};
    };
} 

#endif


