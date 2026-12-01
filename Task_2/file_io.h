#ifndef TEMPLATES_H
#define TEMPLATES_H
#include <fstream>
#include <iterator>
#include <vector>

// 写入文件
template<typename T>
[[nodiscard]] bool file_output(const T &t, const std::string &filename, std::ios::openmode mode = std::ios::app) {
    std::ofstream file_writer(filename, mode);
    if (!file_writer) {
        return false;
    }

    file_writer << t << std::endl;

    if (!file_writer) {
        return false;
    }

    file_writer.close();
    if (file_writer.fail()) {
        return false;
    }

    return true;
}

template<typename T>
[[nodiscard]] bool file_output(const std::vector<T> &vec, const std::string &filename,
                               std::ios::openmode mode = std::ios::app) {
    for (auto element: vec) {
        if (!file_output(element, filename)) {
            return false;
        }
    }
    return true;
}

// 读取文件
template<typename T>
[[nodiscard]] bool file_input(T &t, const std::string &filename, std::ios::openmode mode = std::ios::in) {
    std::ifstream file_reader(filename, mode);
    if (!file_reader.is_open()) return false;

    using value_type = typename T::value_type;
    std::istream_iterator<value_type> first = std::istream_iterator<value_type>(file_reader), last;
    std::copy(first, last, std::inserter(t, t.end()));

    return file_reader.eof();
}
#endif //TEMPLATES_H
