#include <fileio.h>
#include <log.h>

#include <psl/fstream.h>

namespace pine {

psl::string read_string_file(psl::string_view filename) {
  auto file = psl::ScopedFile(filename, psl::ios::in);
  if (!file.is_open()) SEVERE("Unable to open file `", filename, '`');
  size_t size = file.size();
  auto str = psl::string(file.size());
  file.read(&str[0], size);
  return str;
}
void write_string_file(psl::string_view filename, psl::string_view content) {
  auto file = psl::ScopedFile(filename, psl::ios::out);
  if (!file.is_open()) WARNING("Unable to create file `", filename, '`');
  file.write(content.data(), content.size());
}

}  // namespace pine
