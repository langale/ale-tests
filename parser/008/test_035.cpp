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

#include <tests/parser/008/utils.hpp>

#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("1 != a_{2} < ... < b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Less_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} < ... < b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Less_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != (a_{2} < ... < b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Less_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} and b_{3} < ... < c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Less_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} <= ... <= b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Less_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} <= ... <= b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Less_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != a_{2} and b_{3} <= ... <= c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Less_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} > ... > b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} > ... > b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != a_{2} and b_{3} > ... > c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Greater_Than, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} >= ... >= b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} >= ... >= b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Greater_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != a_{2} and b_{3} >= ... >= c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Greater_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} == ... == b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} == ... == b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != a_{2} and b_{3} == ... == c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != a_{2} != ... != b_{3} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Not_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"b"sv, 4ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

TEST_CASE("1 != (a_{2} != ... != b_{3}) != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Comparison_Not_Equal);
	DYNAMIC_CAST(comp, ale::ast::ComparisonNotEqualNode, m.node);

	const auto& children = comp->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Comparison_Not_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(third, 5);
	}
}

TEST_CASE("1 != a_{2} and b_{3} != ... != c_{4} and c_{4} != 5")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.node->get_node_type(), node_type_e::Logical_And);
	DYNAMIC_CAST(logical, ale::ast::LogicalAndNode, m.node);

	const auto& children = logical->get_children();
	{
		const auto& first = children.at(0);
		const ValVec vals{1ull, "a"sv};
		const StringVec types{uint_type, subvar_type};
		const IntVec num_children{0, 1};
		CHECK_COMPARISON_NE(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		const auto varseq = make_varseq(
			"b", {3}, "c", {4}, node_type_e::Comparison_Not_Equal, false
		);
		CHECK_VARIABLE_SEQUENCE_NODE_1(second, varseq);
	}
	{
		const auto& third = children.at(2);
		const ValVec vals{"c"sv, 5ull};
		const StringVec types{subvar_type, uint_type};
		const IntVec num_children{1, 0};
		CHECK_COMPARISON_NE(third, types, vals, num_children);
	}
}

MAIN_TESTS
