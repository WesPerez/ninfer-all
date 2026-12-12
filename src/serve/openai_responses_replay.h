#pragma once

#include <string>
#include <string_view>

namespace ninfer::serve {

// A versioned, checksummed replay carrier, not encrypted or authenticated storage.
std::string encode_openai_reasoning_replay(std::string_view model, std::string_view id,
                                           std::string_view text);
std::string decode_openai_reasoning_replay(std::string_view carrier, std::string_view model,
                                           std::string_view id);

} // namespace ninfer::serve
