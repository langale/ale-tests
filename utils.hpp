/*********************************************************************
 *
 * Tests for the ALE language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#pragma once

#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <sstream>
#include <vector>
#include <string>

#if defined ALE_LOGGING_MESSAGES

#include <ale/logger/logger.hpp>

#define MAIN_TESTS                                                             \
	int main(int argc, char **argv)                                            \
	{                                                                          \
		auto& l = ale::logger::get_instance();                                 \
		l.use_terminal_only();                                                 \
		doctest::Context context;                                              \
		context.applyCommandLine(argc, argv);                                  \
		return context.run();                                                  \
	}

#else

#define MAIN_TESTS                                                             \
	int main(int argc, char **argv)                                            \
	{                                                                          \
		doctest::Context context;                                              \
		context.applyCommandLine(argc, argv);                                  \
		return context.run();                                                  \
	}

#endif

#define DYNAMIC_CAST(var, type, N)                                             \
	auto var = dynamic_cast<const type * const>(N.get());                      \
	REQUIRE_NE(var, nullptr);

template <typename type_t>
struct std::formatter<std::vector<type_t>> : std::formatter<std::string> {
	auto format(const std::vector<type_t>& v, std::format_context& ctx) const
	{
		auto out = ctx.out();
		if (v.size() > 0) {
			std::format_to(out, "{}", v[0]);
			for (size_t i = 1; i < v.size(); ++i) {
				std::format_to(out, ", {}", v[i]);
			}
		}
		return out;
	}
};

namespace doctest {

// This operator is needed inside 'namespace doctest' otherwise doctest will
// complain that 'operator <<' is not defined for std::vector<T>
template <typename type_t, typename stream_t>
stream_t& operator<< (stream_t& os, const std::vector<type_t>& v)
{
	os << std::format("{}", v).c_str();
	return os;
}

template <typename type_t>
struct StringMaker<std::vector<type_t>> {
	static String convert(const std::vector<type_t>& v)
	{
		std::ostringstream oss;
		oss << '{' << v << '}';
		return oss.str().c_str();
	}
};

} // namespace doctest

#include <ale/lexer/utils/token-type-enum.hpp>
#include <ale/lexer/lexer.hpp>

#include <ale/parser/utils/error-enum.hpp>
#include <ale/parser/utils/rule-enum.hpp>
#include <ale/parser/utils/parse-result.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
using UnmatchedRule = ale::parser::UnmatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

#define ALE_TEST_CASE_TOKENIZE                                                 \
	const auto test_name_m = doctest::detail::g_cs->currentTest->m_name;       \
	auto read_res_m = ale::lexer::read_chars(test_name_m);                     \
	CHECK(read_res_m.has_value());                                             \
	const auto chars_m = std::move(*read_res_m);                               \
	auto tokenize_res_m = ale::lexer::tokenize(chars_m);

#define ALE_TEST_CASE_TOKENIZE_CHECK(v)                                        \
	ALE_TEST_CASE_TOKENIZE;                                                    \
	CHECK(tokenize_res_m.has_value());                                         \
	auto v = std::move(*tokenize_res_m);

#define ALE_TEST_CASE_BUILD_AST(v, func)                                       \
	ALE_TEST_CASE_TOKENIZE_CHECK(v);                                           \
	auto res = func(v, 0);
