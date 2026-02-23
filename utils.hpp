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
#include <array>

static constexpr std::string double_type = "double";
static constexpr std::string bool_type = "bool";
static constexpr std::string int_type = "int64";
static constexpr std::string uint_type = "uint64";
static constexpr std::string var_type = "var";
static constexpr std::string subvar_type = "sub_var";

static constexpr std::array types_uint_2{uint_type, uint_type};
static constexpr std::array types_uint_3{uint_type, uint_type, uint_type};
static constexpr std::array types_uint_4{
	uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_5{
	uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_6{
	uint_type, uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_7{
	uint_type, uint_type, uint_type, uint_type, uint_type, uint_type, uint_type
};
static constexpr std::array types_uint_8{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};
static constexpr std::array types_uint_9{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};
static constexpr std::array types_uint_10{
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type,
	uint_type
};

static constexpr std::array types_bool_2{bool_type, bool_type};
static constexpr std::array types_bool_3{bool_type, bool_type, bool_type};
static constexpr std::array types_bool_4{
	bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_5{
	bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_6{
	bool_type, bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_7{
	bool_type, bool_type, bool_type, bool_type, bool_type, bool_type, bool_type
};
static constexpr std::array types_bool_8{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};
static constexpr std::array types_bool_9{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};
static constexpr std::array types_bool_10{
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type,
	bool_type
};

static constexpr std::array types_var_2{var_type, var_type};
static constexpr std::array types_var_3{var_type, var_type, var_type};
static constexpr std::array types_var_4{var_type, var_type, var_type, var_type};
static constexpr std::array types_var_5{
	var_type, var_type, var_type, var_type, var_type
};

static constexpr std::array types_subvar_2{subvar_type, subvar_type};
static constexpr std::array types_subvar_3{
	subvar_type, subvar_type, subvar_type
};
static constexpr std::array types_subvar_4{
	subvar_type, subvar_type, subvar_type, subvar_type
};
static constexpr std::array types_subvar_5{
	subvar_type, subvar_type, subvar_type, subvar_type, subvar_type
};

using StringVec = std::vector<std::string>;
using BoolVec = std::vector<bool>;
using IntVec = std::vector<int64_t>;

#if defined ALE_LOGGING_MESSAGES

#include <ale/logger/Logger.hpp>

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
	CHECK_NE(var, nullptr);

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

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/lexer.hpp>

#include <ale/parser/utils/error_enum.hpp>
#include <ale/parser/utils/rule_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
using UnmatchedRule = ale::parser::UnmatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

#define ALE_TOKENIZE_TEST_CASE(v)                                              \
	auto read_res =                                                            \
		ale::lexer::read_chars(doctest::detail::g_cs->currentTest->m_name);    \
	CHECK(std::holds_alternative<ale::lexer::SuccessfulRead>(read_res));       \
	const auto chars =                                                         \
		std::move(std::get<ale::lexer::SuccessfulRead>(read_res));             \
	auto tokenize_res = ale::lexer::tokenize(chars);                           \
	CHECK(tokenize_res.has_value());                                           \
	auto v = std::move(*tokenize_res);

#define ALE_BUILD_AST_TEST_CASE(v, func)                                       \
	ALE_TOKENIZE_TEST_CASE(v);                                                 \
	auto res = func(v, 0);
