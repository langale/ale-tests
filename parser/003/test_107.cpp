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

#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variable_sequence.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

static constexpr auto MAIN_TOKEN_TYPE = token_type_e::Logical_And;
static constexpr auto MAIN_NODE_TYPE = node_type_e::Logical_And;

TEST_CASE(
	"(a_{1}_{2} + ... + a_{3}_{4}) and ... and (a_{5}_{6} + ... + a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Plus, token_type_e::Plus
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Addition,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Addition,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} - ... - a_{3}_{4}) and ... and (a_{5}_{6} + ... + a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Dash, token_type_e::Plus
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Subtraction,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Addition,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} - ... - a_{3}_{4}) and ... and (a_{5}_{6} - ... - a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Dash, token_type_e::Dash
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Subtraction,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Subtraction,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} * ... * a_{3}_{4}) and ... and (a_{5}_{6} * ... * a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Asterisk, token_type_e::Asterisk
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Multiplication,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Multiplication,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} / ... / a_{3}_{4}) and ... and (a_{5}_{6} / ... / a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Slash, token_type_e::Slash
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Division,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Division,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} ^ ... ^ a_{3}_{4}) and ... and (a_{5}_{6} ^ ... ^ a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Caret, token_type_e::Caret
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Exponentiation,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Exponentiation,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} % ... % a_{3}_{4}) and ... and (a_{5}_{6} % ... % a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Percentage, token_type_e::Percentage
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Modulus,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Arithmetic_Modulus,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} and ... and a_{3}_{4}) and ... and (a_{5}_{6} and ... and "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Logical_And, token_type_e::Logical_And
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Logical_And,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Logical_And,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} or ... or a_{3}_{4}) and ... and (a_{5}_{6} or ... or "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Logical_Or, token_type_e::Logical_Or
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Logical_Or,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Logical_Or,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} == ... == a_{3}_{4}) and ... and (a_{5}_{6} == ... == "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Equal, token_type_e::Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Equal,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Equal,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} != ... != a_{3}_{4}) and ... and (a_{5}_{6} != ... != "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Not_Equal, token_type_e::Not_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Not_Equal,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Not_Equal,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} < ... < a_{3}_{4}) and ... and (a_{5}_{6} < ... < a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Less_Than, token_type_e::Less_Than
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Less_Than,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Less_Than,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} <= ... <= a_{3}_{4}) and ... and (a_{5}_{6} <= ... <= "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Less_Equal, token_type_e::Less_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Less_Equal,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Less_Equal,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} > ... > a_{3}_{4}) and ... and (a_{5}_{6} > ... > a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE, token_type_e::Greater_Than, token_type_e::Greater_Than
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Greater_Than,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Greater_Than,
			node_type_e::Subscripted_Variable
		);
	}
}

TEST_CASE(
	"(a_{1}_{2} >= ... >= a_{3}_{4}) and ... and (a_{5}_{6} >= ... >= "
	"a_{7}_{8})"
)
{
	ale::lexer::TokenVector v = make_composite_expression(
		MAIN_TOKEN_TYPE,
		token_type_e::Greater_Equal,
		token_type_e::Greater_Equal
	);

	{
		auto res = ale::parser::parse_variable_sequence(v, 0);
		CHECK(ale::parser::result_is_unmatched_rule(res));
	}

	auto res = ale::parser::parse_nested_variable_sequence(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Variable_Sequence);

	auto first_level = DYNAMIC_CAST(ale::ast::VariableSequenceNode, m.node);
	CHECK_NE(first_level->get_operator(), nullptr);
	CHECK_EQ(first_level->get_operator()->get_node_type(), MAIN_NODE_TYPE);
	{
		auto left = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_left_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			left,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Greater_Equal,
			node_type_e::Subscripted_Variable
		);
	}
	{
		auto right = DYNAMIC_CAST(
			ale::ast::VariableSequenceNode, first_level->get_right_child()
		);
		CHECK_SIMPLE_VARIABLE_SEQUENCE(
			right,
			node_type_e::Subscripted_Variable,
			node_type_e::Comparison_Greater_Equal,
			node_type_e::Subscripted_Variable
		);
	}
}

MAIN_TESTS
