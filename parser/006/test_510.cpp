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

#include <tests/parser/006/utils.hpp>

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("(1 + a_{2} + ... + b_{3}) + c_{4}_{5}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq =
		make_varseq("a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{1ull, varseq, "c"sv};
	const StringVec types{uint_type, varseq_type, subvar_type};
	const IntVec num_children{0, 0, 2};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a_{2} + ... + b_{3} + c_{4}_{5})")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{1ull, varseq, "c"sv};
	const StringVec types{uint_type, varseq_type, subvar_type};
	const IntVec num_children{0, 0, 2};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("(a_{2} + ... + b_{3} + c_{4}_{5}_{6}) + 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{varseq, "c"sv, 1ull};
	const StringVec types{varseq_type, subvar_type, uint_type};
	const IntVec num_children{0, 3, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("a_{2} + ... + b_{3} + (c_{4}_{5}_{6} + 1)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{varseq, "c"sv, 1ull};
	const StringVec types{varseq_type, subvar_type, uint_type};
	const IntVec num_children{0, 3, 0};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("1 + (a_{2} + ... + b_{3} + c_{4}) + d_{5}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{1ull, varseq, "c"sv, "d"sv};
	const StringVec types{uint_type, varseq_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 1, 1};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE("(1 + a_{2} + ... + b_{3} + c_{4}) + d_{5}")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Addition, false
	);

	const ValVec vals{1ull, varseq, "c"sv, "d"sv};
	const StringVec types{uint_type, varseq_type, subvar_type, subvar_type};
	const IntVec num_children{0, 0, 1, 1};
	CHECK_ADDITION(m.node, types, vals, num_children);
}

TEST_CASE(
	"c_{9} + [a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + "
	"b_{7}_{8}]"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "c", 1);
	}
	{
		const auto& second = children.at(1);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(second, vs_left, vs_parent, vs_right);
	}
}

TEST_CASE(
	"c_{9}_{10} + ([a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + "
	"b_{7}_{8}])"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "c", 2);
	}
	{
		const auto& second = children.at(1);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(second, vs_left, vs_parent, vs_right);
	}
}

TEST_CASE(
	"([a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + b_{7}_{8}]) + "
	"c_{9}"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(first, vs_left, vs_parent, vs_right);
	}
	{
		const auto& second = children.at(1);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(second, "c", 1);
	}
}

TEST_CASE(
	"([a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + b_{7}_{8}]) + c_{9}_{10}"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 2);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(first, vs_left, vs_parent, vs_right);
	}
	{
		const auto& second = children.at(1);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(second, "c", 2);
	}
}

TEST_CASE(
	"(d_{11} + [a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + b_{7}_{8}]) + c_{9}_{10}"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 3);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "d", 1);
	}
	{
		const auto& second = children.at(1);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(second, vs_left, vs_parent, vs_right);
	}
	{
		const auto& third = children.at(2);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(third, "c", 2);
	}
}

TEST_CASE(
	"d_{11} + ([a_{1}_{2} + ... + b_{3}_{4}] + ... + [a_{5}_{6} + ... + b_{7}_{8}] + c_{9}_{10})"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(addition, ale::ast::ArithmeticAdditionNode, m.node);
	CHECK_EQ(addition->get_num_children(), 3);

	const auto& children = addition->get_children();
	{
		const auto& first = children.at(0);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(first, "d", 1);
	}
	{
		const auto& second = children.at(1);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_left = make_varseq(
			"a", {1, 2}, "b", {3, 4}, node_type_e::Arithmetic_Addition, false
		);
		const auto vs_right = make_varseq(
			"a", {5, 6}, "b", {7, 8}, node_type_e::Arithmetic_Addition, false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(second, vs_left, vs_parent, vs_right);
	}
	{
		const auto& third = children.at(2);
		CHECK_SUBSCRIPTED_VARIABLE_NODE(third, "c", 2);
	}
}

MAIN_TESTS
