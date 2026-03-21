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

#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

// ---------------------------------------------------------------------

TEST_CASE("100 >= 10 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("100 >= 10 <= 20 >= 5 >= 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5, 1};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 20 >= 5 >= 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5, 1};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 10 <= 20 and 21 >= 5 >= 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5, 1};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 20 and 21 >= 5 >= 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5, 1};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("100 >= 50 >= 10 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 50, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 50 >= 10 and 11 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 50, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 50 >= 10 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 50, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 50 >= 10 and 11 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 50, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 20};
		CHECK_COMPARISON_LE(second, types_uint_2, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("100 >= 10 <= 15 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 15 <= 20 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 <= 15 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

TEST_CASE("100 >= 10 and 11 <= 15 <= 20 and 21 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 10};
		CHECK_COMPARISON_GE(first, types_uint_2, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 5};
		CHECK_COMPARISON_GE(third, types_uint_2, values);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("100 >= 70 >= 10 <= 15 <= 20 >= 10 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 70, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 10, 5};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 70 >= 10 and 11 <= 15 <= 20 >= 10 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 70, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{20, 10, 5};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 70 >= 10 <= 15 <= 20 and 21 >= 10 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 70, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{10, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 10, 5};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

TEST_CASE("100 >= 70 >= 10 and 11 <= 15 <= 20 and 21 >= 10 >= 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);

	DYNAMIC_CAST(n, ale::ast::LogicalAndNode, m.node);

	const auto& children = n->get_children();
	{
		const auto& first = children.at(0);
		const IntVec values{100, 70, 10};
		CHECK_COMPARISON_GE(first, types_uint_3, values);
	}
	{
		const auto& second = children.at(1);
		const IntVec values{11, 15, 20};
		CHECK_COMPARISON_LE(second, types_uint_3, values);
	}
	{
		const auto& third = children.at(2);
		const IntVec values{21, 10, 5};
		CHECK_COMPARISON_GE(third, types_uint_3, values);
	}
}

MAIN_TESTS
