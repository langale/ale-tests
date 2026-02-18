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

#include <tests/utils.hpp>
#include <tests/parser/003/utils.hpp>

#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variable_sequence.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE(
	"(a_{1}_{2} + ... + a_{3}_{4}) and ... and (a_{5}_{6} + ... + "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And, token_type_e::Plus, token_type_e::Plus
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} - ... - a_{3}_{4}) and ... and (a_{5}_{6} - ... - "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And, token_type_e::Dash, token_type_e::Dash
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} * ... * a_{3}_{4}) and ... and (a_{5}_{6} * ... * "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Asterisk,
		token_type_e::Asterisk
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} / ... / a_{3}_{4}) and ... and (a_{5}_{6} / ... / "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And, token_type_e::Slash, token_type_e::Slash
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} ^ ... ^ a_{3}_{4}) and ... and (a_{5}_{6} ^ ... ^ "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And, token_type_e::Caret, token_type_e::Caret
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} % ... % a_{3}_{4}) and ... and (a_{5}_{6} % ... % "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Percentage,
		token_type_e::Percentage
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} and ... and a_{3}_{4}) and ... and (a_{5}_{6} and ... and "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Logical_And,
		token_type_e::Logical_And
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} or ... or a_{3}_{4}) and ... and (a_{5}_{6} or ... or "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Logical_Or,
		token_type_e::Logical_Or
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} == ... == a_{3}_{4}) and ... and (a_{5}_{6} == ... == "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And, token_type_e::Equal, token_type_e::Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} != ... != a_{3}_{4}) and ... and (a_{5}_{6} != ... != "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Not_Equal,
		token_type_e::Not_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} < ... < a_{3}_{4}) and ... and (a_{5}_{6} < ... < a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Less_Than,
		token_type_e::Less_Than
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} <= ... <= a_{3}_{4}) and ... and (a_{5}_{6} <= ... <= "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Less_Equal,
		token_type_e::Less_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} > ... > a_{3}_{4}) and ... and (a_{5}_{6} > ... > a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Greater_Than,
		token_type_e::Greater_Than
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

TEST_CASE(
	"(a_{1}_{2} >= ... >= a_{3}_{4}) and ... and (a_{5}_{6} >= ... >= "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		token_type_e::Logical_And,
		token_type_e::Greater_Equal,
		token_type_e::Greater_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
}

MAIN_TESTS
