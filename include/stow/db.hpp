#include <filesystem>

namespace stow {
	struct Options {
		bool create_if_missing = true;
	};

	class DB {
		public:
			static auto open(const std::filesystem::path& dir, Options opts) -> DB;
	};
}
