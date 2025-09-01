#pragma once
#include <psl/string.h>

namespace pine {

psl::string read_string_file(psl::string_view filename);
void write_string_file(psl::string_view filename, psl::string_view content);

}  // namespace pine
