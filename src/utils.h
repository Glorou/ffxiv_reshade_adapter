#pragma once

#include <expected>
#include <filesystem>
#include <functional>
#include <span>
#include <string>
#include <memory>
#include <vector>

#include <Windows.h>

#include <srell.hpp>
namespace utils {
	class loaded_module {
		HMODULE m_hModule;

	public:
		loaded_module(void *hModule) : m_hModule(reinterpret_cast<HMODULE>(hModule)) {}

		template<typename T> T &ref_as(size_t offset) const { return *reinterpret_cast<T *>(address(offset)); }
		char *address(size_t offset = 0) const { return reinterpret_cast<char *>(m_hModule) + offset; }

		std::span<IMAGE_SECTION_HEADER> section_headers() const;
		IMAGE_SECTION_HEADER &section_header(const char *pcszSectionName) const;
		std::span<char> section(size_t index) const;
		std::span<char> section(const char *pcszSectionName) const;
	};

	class signature_finder {
		std::vector<std::span<const char>> m_ranges;
		std::vector<srell::regex> m_patterns;
	public:
		signature_finder &look_in(const void *pFirst, size_t length);
		signature_finder &look_in(const loaded_module &m, const char *sectionName);

		template<typename T>
		signature_finder &look_in(std::span<T> s) {
			return look_in(s.data(), s.size());
		}

		signature_finder &look_for(std::string_view pattern, std::string_view mask, char cExactMatch = 'x', char cWildcard = '.');
		signature_finder &look_for(std::string_view pattern, char wildcardMask);
		signature_finder &look_for(std::string_view pattern);
		signature_finder &look_for_hex(std::string_view pattern);

		template<size_t len>
		signature_finder &look_for(char pattern[len]) {
			static_assert(len == 5);
		}

		struct result {
			std::span<const char> Match;
			size_t PatternIndex;
			size_t MatchIndex;
			size_t CaptureIndex;

			const char *resolve_jump_target(size_t instructionOffset = 0) const;

			template<typename T>
			T resolve_jump_target(size_t instructionOffset = 0) const {
				return reinterpret_cast<T>(const_cast<char *>(resolve_jump_target(instructionOffset)));
			}

			template<typename T>
			T get_as(size_t offset = 0) const {
				return reinterpret_cast<T>(const_cast<char *>(&Match[offset]));
			}
		};

		std::vector<result> find(size_t minCount, size_t maxCount, bool bErrorOnMoreThanMaximum) const;

		result find_one() const;
	};
};
