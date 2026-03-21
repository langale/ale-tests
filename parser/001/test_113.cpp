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

#include <tests/parser/001/utils.hpp>

#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

TEST_CASE("(1 >= 2)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	const IntVec values{1, 2};
	CHECK_COMPARISON_GE(m.node, types_uint_2, values);
}

TEST_CASE("(1 >= 2 >= 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	const IntVec values{1, 2, 3};
	CHECK_COMPARISON_GE(m.node, types_uint_3, values);
}

TEST_CASE("(1 >= 2) >= 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_EQ(n->get_num_children(), 2);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, uint_type, 3);
	}
}

TEST_CASE("(1 >= 2) >= 3 >= 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_EQ(n->get_num_children(), 3);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		CHECK_CHILD_NODE(second, uint_type, 3);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, uint_type, 4);
	}
}

TEST_CASE("(1 >= 2) >= (3 >= 4)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_EQ(n->get_num_children(), 2);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{1, 2};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{3, 4};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
}

TEST_CASE("1 >= (2 >= 3) >= 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));
	
	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Greater_Equal);

	DYNAMIC_CAST(n, ale::ast::ComparisonGreaterEqualNode, m.node);
	CHECK_EQ(n->get_num_children(), 3);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		CHECK_CHILD_NODE(first, uint_type, 1);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{2, 3};
		CHECK_COMPARISON_GE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		CHECK_CHILD_NODE(third, uint_type, 4);
	}
}

MAIN_TESTS
