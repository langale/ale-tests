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

#include <tests/parser/007/utils.hpp>

#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("10 >= a <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a and b <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1} <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1} and b_{2} <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1}_{2} <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{2, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1}_{2} and b_{3}_{4} <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{2, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("10 >= 50 >= a <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, var_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a and b <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, var_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1} <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1} and b_{2} <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1}_{2} <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{2, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1}_{3} and b_{2}_{4} <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 200ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{2, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("10 >= a <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{var_type, uint_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a and b <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{var_type, uint_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{1, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1} and b_{2} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{1, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1}_{2} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{2, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= a_{1}_{3} and b_{2}_{4} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{2, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

// ---------------------------------------------------------------------

TEST_CASE("10 >= 50 >= a <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, var_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{var_type, uint_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a and b <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, var_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{var_type, uint_type, uint_type};
		const IntVec num_children{0, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{1, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1} and b_{2} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 1};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{1, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1}_{2} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"a"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{2, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

TEST_CASE("10 >= 50 >= a_{1}_{3} and b_{2}_{4} <= 150 <= 200 >= 300")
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
		const ValVec vals{10ull, 50ull, "a"sv};
		const StringVec types{uint_type, uint_type, subvar_type};
		const IntVec num_children{0, 0, 2};
		CHECK_COMPARISON_GE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"b"sv, 150ull, 200ull};
		const StringVec types{subvar_type, uint_type, uint_type};
		const IntVec num_children{2, 0, 0};
		CHECK_COMPARISON_LE(second, types, vals, num_children);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{200ull, 300ull};
		const StringVec types{uint_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_COMPARISON_GE(third, types, vals, num_children);
	}
}

MAIN_TESTS
