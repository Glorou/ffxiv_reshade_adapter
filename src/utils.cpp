#include <mutex>
#include <ranges>

#include <Windows.h>
#include <PathCch.h>
#include <Psapi.h>
#define NMD_ASSEMBLY_IMPLEMENTATION

#include "nmd_assembly.h"

#include "utils.h"

std::span<IMAGE_SECTION_HEADER> utils::loaded_module::section_headers() const {
	const auto &dosHeader = ref_as<IMAGE_DOS_HEADER>(0);
	const auto &ntHeader32 = ref_as<IMAGE_NT_HEADERS32>(dosHeader.e_lfanew);
	// Since this does not refer to OptionalHeader32/64 else than its offset, we can use either.
	return { IMAGE_FIRST_SECTION(&ntHeader32), ntHeader32.FileHeader.NumberOfSections };
}

IMAGE_SECTION_HEADER &utils::loaded_module::section_header(const char *pcszSectionName) const {
	for (auto &section : section_headers()) {
		if (strncmp(reinterpret_cast<const char *>(section.Name), pcszSectionName, IMAGE_SIZEOF_SHORT_NAME) == 0)
			return section;
	}

	throw std::out_of_range(std::format("Section [{}] not found", pcszSectionName));
}

std::span<char> utils::loaded_module::section(size_t index) const {
	auto &sectionHeader = section_headers()[index];
	return { address(sectionHeader.VirtualAddress), sectionHeader.Misc.VirtualSize };
}

std::span<char> utils::loaded_module::section(const char *pcszSectionName) const {
	auto &sectionHeader = section_header(pcszSectionName);
	return { address(sectionHeader.VirtualAddress), sectionHeader.Misc.VirtualSize };
}
utils::signature_finder &utils::signature_finder::look_in(const void *pFirst, size_t length) {
	if (length)
		m_ranges.emplace_back(std::span(reinterpret_cast<const char *>(pFirst), length));

	return *this;
}

utils::signature_finder &utils::signature_finder::look_in(const loaded_module &m, const char *sectionName) {
	return look_in(m.section(sectionName));
}

utils::signature_finder &utils::signature_finder::look_for(std::string_view pattern, std::string_view mask, char cExactMatch, char cWildcard) {
	if (pattern.size() != mask.size())
		throw std::runtime_error("Length of pattern does not match the length of mask.");

	std::string buf;
	buf.reserve(pattern.size() * 4);
	for (size_t i = 0; i < pattern.size(); i++) {
		const auto c = pattern[i];
		if (mask[i] == cWildcard) {
			buf.push_back('.');
		}
		else if (mask[i] == cExactMatch) {
			buf.push_back('\\');
			buf.push_back('x');
			buf.push_back((c >> 4) < 10 ? (c >> 4) - 10 : 'A' + (c >> 4) - 10);
			buf.push_back((c & 15) < 10 ? (c & 15) - 10 : 'A' + (c & 15) - 10);
		}
	}
	m_patterns.emplace_back(buf, srell::regex_constants::dotall);
	return *this;
}

utils::signature_finder &utils::signature_finder::look_for(std::string_view pattern, char wildcardMask) {
	std::string buf;
	buf.reserve(pattern.size() * 4);
	for (const auto &c : pattern) {
		if (c == wildcardMask) {
			buf.push_back('.');
		}
		else {
			buf.push_back('\\');
			buf.push_back('x');
			buf.push_back((c >> 4) < 10 ? '0' + (c >> 4) : 'A' + (c >> 4) - 10);
			buf.push_back((c & 15) < 10 ? '0' + (c & 15) : 'A' + (c & 15) - 10);
		}
	}
	m_patterns.emplace_back(buf, srell::regex_constants::dotall);
	return *this;
}

utils::signature_finder &utils::signature_finder::look_for(std::string_view pattern) {
	std::string buf;
	buf.reserve(pattern.size() * 4);
	for (const auto &c : pattern) {
		buf.push_back('\\');
		buf.push_back('x');
		buf.push_back((c >> 4) < 10 ? '0' + (c >> 4) : 'A' + (c >> 4) - 10);
		buf.push_back((c & 15) < 10 ? '0' + (c & 15) : 'A' + (c & 15) - 10);
	}
	m_patterns.emplace_back(buf, srell::regex_constants::dotall);
	return *this;
}

utils::signature_finder &utils::signature_finder::look_for_hex(std::string_view pattern) {
	std::string buf;
	buf.reserve(pattern.size());
	bool bHighByte = true;
	for (size_t i = 0; i < pattern.size(); i++) {
		int n = -1;
		if ('0' <= pattern[i] && pattern[i] <= '9')
			n = pattern[i] - '0';
		else if ('a' <= pattern[i] && pattern[i] <= 'f')
			n = 10 + pattern[i] - 'A';
		else if ('A' <= pattern[i] && pattern[i] <= 'F')
			n = 10 + pattern[i] - 'A';
		else if (pattern[i] == '?' && i + 1 < pattern.size() && pattern[i + 1] == '?') {
			i++;
			n = -2;
		}
		else if (pattern[i] == '?')
			n = -2;

		if (n == -1)
			continue;
		else if (n == -2) {
			if (!bHighByte) {
				buf.insert(buf.begin() + buf.size() - 1, '0');
				bHighByte = true;
			}
			buf.push_back('.');
			continue;
		}

		if (bHighByte) {
			buf.push_back('\\');
			buf.push_back('x');
		}
		buf.push_back(pattern[i]);
		bHighByte = !bHighByte;
	}
	m_patterns.emplace_back(buf, srell::regex_constants::dotall);
	return *this;
}

const char *utils::signature_finder::result::resolve_jump_target(size_t instructionOffset) const {
	nmd_x86_instruction instruction {};
	if (!nmd_x86_decode(&Match[instructionOffset], NMD_X86_MAXIMUM_INSTRUCTION_LENGTH, &instruction, NMD_X86_MODE_64, NMD_X86_DECODER_FLAGS_ALL))
		throw std::runtime_error("Matched address does not have a valid assembly instruction");

	size_t numExplicitOperands = 0;
	for (size_t i = 0; i < instruction.num_operands; i++)
		numExplicitOperands += instruction.operands[i].is_implicit ? 0 : 1;
	if (numExplicitOperands != 1)
		throw std::runtime_error("Number of operands at the instruction at matched address is not 1");

	if (!(instruction.group & NMD_GROUP_CALL) && !(instruction.group & NMD_GROUP_JUMP))
		throw std::runtime_error("The instruction at matched address is not a call or jump instruction");

	const auto &arg1 = instruction.operands[0];
	if (arg1.type != NMD_X86_OPERAND_TYPE_IMMEDIATE)
		throw std::runtime_error("The first operand for the instruction at matched address is not an immediate value");

	return &Match[instructionOffset] + instruction.length + arg1.fields.imm;
}

std::vector<utils::signature_finder::result> utils::signature_finder::find(size_t minCount, size_t maxCount, bool bErrorOnMoreThanMaximum) const {
	std::vector<result> res;

	for (const auto &rangeSpan : m_ranges) {
		for (size_t patternIndex = 0; patternIndex < m_patterns.size(); patternIndex++) {
			srell::match_results<std::span<const char>::iterator> matches;
			auto ptr = rangeSpan.begin();
			for (size_t matchIndex = 0;; ptr = matches[0].first + 1, matchIndex++) {
				if (!m_patterns[patternIndex].search(ptr, rangeSpan.end(), rangeSpan.begin(), matches, srell::regex_constants::match_flag_type::match_default))
					break;

				for (size_t captureIndex = 0; captureIndex < matches.size(); captureIndex++) {
					const auto &capture = matches[captureIndex];
					res.emplace_back(
						std::span(capture.first, capture.second),
						patternIndex,
						matchIndex,
						captureIndex);

					if (bErrorOnMoreThanMaximum) {
						if (res.size() > maxCount)
							throw std::runtime_error(std::format("Found {} result(s), wanted at most {} results", res.size(), maxCount));
					}
					else if (res.size() == maxCount)
						return res;
				}
			}
		}
	}

	if (res.size() < minCount)
		throw std::runtime_error(std::format("Found {} result(s), wanted at least {} results", res.size(), minCount));

	return res;
}

utils::signature_finder::result utils::signature_finder::find_one() const {
	return find(1, 1, false).front();
}
