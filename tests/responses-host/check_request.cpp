// Validate an actual client request against the production Responses parser without a GPU.
// The input file stays local; output contains counts and errors, never request contents.
#include "serve/openai_responses.h"
#include "serve/translate.h"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "usage: check_request request.json\n"; return 2; }
    try {
        std::ifstream input(argv[1]);
        if (!input) { throw std::runtime_error("cannot read request file"); }
        ninfer::serve::RequestJson body;
        input >> body;
        const auto parsed = ninfer::serve::parse_openai_responses_create_request(body, {});
        ninfer::serve::OpenAIResponsesStore store(16, 1U << 20);
        const auto resolved = ninfer::serve::resolve_openai_responses_prompt(parsed.prompt, store, "probe", false);
        const auto prompt = ninfer::serve::to_prompt_input(resolved.generation, {}, {});
        std::cout << "parsed_tools=" << resolved.generation.tools.size()
                  << " messages=" << prompt.messages.size() << '\n';
    } catch (const ninfer::serve::ApiException& error) {
        std::cerr << error.error().code << ": " << error.error().message << '\n'; return 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n'; return 1;
    }
    return 0;
}
