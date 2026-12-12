#include "serve/openai_responses_replay.h"

#include "models/qwen3_5/frontend/digest.h"
#include "serve/request_validation.h"

#include <nlohmann/json.hpp>

namespace ninfer::serve {
namespace {
constexpr std::string_view prefix = "ninfer-reasoning-v1:";
std::string checksum(const nlohmann::json& payload) {
    namespace digest = ninfer::models::qwen3_5::frontend;
    return digest::sha256_hex(digest::sha256(payload.dump()));
}
}

std::string encode_openai_reasoning_replay(std::string_view model, std::string_view id,
                                           std::string_view text) {
    nlohmann::json payload = {{"model", model}, {"id", id}, {"text", text}};
    return std::string(prefix) +
           nlohmann::json{{"payload", payload}, {"sha256", checksum(payload)}}.dump();
}

std::string decode_openai_reasoning_replay(std::string_view carrier, std::string_view model,
                                           std::string_view id) {
    const auto reject = [] {
        bad_request("reasoning replay requires this server's intact versioned state or raw "
                    "reasoning_text; another provider's opaque state and summaries cannot "
                    "reconstruct the model context", "input", "reasoning_content_not_supported");
    };
    if (!carrier.starts_with(prefix)) { reject(); }
    const auto envelope = nlohmann::json::parse(carrier.substr(prefix.size()), nullptr, false);
    if (!envelope.is_object() || envelope.size() != 2 || !envelope.contains("payload") ||
        !envelope.contains("sha256") || !envelope["sha256"].is_string()) { reject(); }
    const auto& payload = envelope["payload"];
    if (!payload.is_object() || payload.size() != 3 || !payload.contains("model") ||
        !payload.contains("id") || !payload.contains("text") || !payload["text"].is_string() ||
        !payload["model"].is_string() || !payload["id"].is_string() ||
        payload["model"].get_ref<const std::string&>() != model ||
        payload["id"].get_ref<const std::string&>() != id ||
        envelope["sha256"] != checksum(payload)) { reject(); }
    return payload["text"].get<std::string>();
}

} // namespace ninfer::serve
