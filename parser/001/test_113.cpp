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
#include <tests/parser/001/utils.hpp>

#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/detail/any_type.hpp>

using MatchError = ale::parser::MatchError;
using MatchedRule = ale::parser::MatchedRule;
using StringVec = std::vector<std::string>;
using BoolVec = std::vector<bool>;
using IntVec = std::vector<uint64_t>;
#define error_e ale::parser::error_e
#define rule_e ale::parser::rule_e
#define token_type_e ale::lexer::token_type_e
#define node_type_e ale::ast::node_type_e

TEST_CASE("(1 >= 2)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	const StringVec types{int_type, int_type};
	const IntVec values{1, 2};
	CHECK_COMPARISON_GE(m.node, types, values);
}

TEST_CASE("(1 >= 2 >= 3)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	const StringVec types{int_type, int_type, int_type};
	const IntVec values{1, 2, 3};
	CHECK_COMPARISON_GE(m.node, types, values);
}

TEST_CASE("(1 >= 2) >= 3")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	auto n = DYNAMIC_CAST(ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_EQ(n->get_num_children(), 2);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const StringVec types{int_type, int_type};
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, int_type, 3);
	}
}

TEST_CASE("(1 >= 2) >= 3 >= 4")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	auto n = DYNAMIC_CAST(ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_EQ(n->get_num_children(), 3);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const StringVec types{int_type, int_type};
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, int_type, 3);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, int_type, 4);
	}
}

TEST_CASE("(1 >= 2) >= (3 >= 4)")
{
	ale::lexer::TokenVector v;
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	auto n = DYNAMIC_CAST(ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_EQ(n->get_num_children(), 2);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const StringVec types{int_type, int_type};
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types, values);
	}
	{
		const auto& second = children.at(1);
		const StringVec types{int_type, int_type};
		const IntVec values{3, 4};
		CHECK_COMPARISON_GE(second, types, values);
	}
}

TEST_CASE("1 >= (2 >= 3) >= 4")
{
	ale::lexer::TokenVector v;
	v.add_token("1", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("(", token_type_e::Parenthesis_Left, 1);
	v.add_token("2", token_type_e::Literal_Number, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("3", token_type_e::Literal_Number, 1);
	v.add_token(")", token_type_e::Parenthesis_Right, 1);
	v.add_token(">=", token_type_e::Op_Greater_Equal, 1);
	v.add_token("4", token_type_e::Literal_Number, 1);
	
	auto res = ale::parser::parse_boolean_expression(v, 0);
	CHECK(ale::parser::result_is_matched_rule(res));
	
	MatchedRule m = std::move(std::get<MatchedRule>(res));
	CHECK_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	auto n = DYNAMIC_CAST(ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_NE(n, nullptr);

	CHECK_EQ(n->get_num_children(), 3);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, int_type, 1);
	}
	{
		const auto& second = children.at(1);
		const StringVec types{int_type, int_type};
		const IntVec values{2, 3};
		CHECK_COMPARISON_GE(second, types, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, int_type, 4);
	}
}

MAIN_TESTS
