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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/parser/arithmetic_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("1 ^ (a_{2} ^ ... ^ b_{3}) ^ c")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{1ull, varseq, "c"sv};
	const StringVec types{uint_type, varseq_type, var_type};
	const IntVec num_children{0, 0, 0};
	CHECK_EXPONENTIATION(m.node, types, vals, num_children);
}

TEST_CASE("1 ^ (a_{2} ^ ... ^ b_{3} ^ c)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(first, 1);
	}
	{
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);

		const auto& second = children.at(1);
		const ValVec vals{varseq, "c"sv};
		const StringVec types{varseq_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(second, types, vals, num_children);
	}
}

TEST_CASE("(1 ^ a_{2} ^ ... ^ b_{3}) ^ c")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const auto& first = children.at(0);
		const ValVec vals{1ull, varseq};
		const StringVec types{uint_type, varseq_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VARIABLE_NODE(second, "c");
	}
}

TEST_CASE("(a_{2} ^ ... ^ b_{3}) ^ c ^ 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const auto varseq = make_varseq(
		"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
	);

	const ValVec vals{varseq, "c"sv, 1ull};
	const StringVec types{varseq_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_EXPONENTIATION(m.node, types, vals, num_children);
}

TEST_CASE("(a_{2} ^ ... ^ b_{3} ^ c) ^ 1")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const auto& first = children.at(0);
		const ValVec vals{varseq, "c"sv};
		const StringVec types{varseq_type, var_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(first, types, vals, num_children);
	}
	{
		const auto& second = children.at(1);
		CHECK_VALUE_UNSIGNED_INTEGER_LITERAL_NODE(second, 1);
	}
}

TEST_CASE("a_{2} ^ ... ^ b_{3} ^ (c ^ 1)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto varseq = make_varseq(
			"a", {2}, "b", {3}, node_type_e::Arithmetic_Exponentiation, false
		);
		const auto& first = children.at(0);
		CHECK_VARIABLE_SEQUENCE_NODE_1(first, varseq);
	}
	{
		const auto& second = children.at(1);
		const ValVec vals{"c"sv, 1ull};
		const StringVec types{var_type, uint_type};
		const IntVec num_children{0, 0};
		CHECK_EXPONENTIATION(second, types, vals, num_children);
	}
}

TEST_CASE(
	"c ^ ([a_{1}_{2} ^ ... ^ b_{3}_{4}] ^ ... ^ [a_{5}_{6} ^ ... ^ b_{7}_{8}])"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "c");
	}
	{
		const auto& second = children.at(1);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Exponentiation, false
		);
		const auto vs_left = make_varseq(
			"a",
			{1, 2},
			"b",
			{3, 4},
			node_type_e::Arithmetic_Exponentiation,
			false
		);
		const auto vs_right = make_varseq(
			"a",
			{5, 6},
			"b",
			{7, 8},
			node_type_e::Arithmetic_Exponentiation,
			false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(second, vs_left, vs_parent, vs_right);
	}
}

TEST_CASE(
	"([a_{1}_{2} ^ ... ^ b_{3}_{4}] ^ ... ^ [a_{5}_{6} ^ ... ^ b_{7}_{8}]) ^ c"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);

		const auto vs_parent = make_varseq(
			"", {}, "", {}, node_type_e::Arithmetic_Exponentiation, false
		);
		const auto vs_left = make_varseq(
			"a",
			{1, 2},
			"b",
			{3, 4},
			node_type_e::Arithmetic_Exponentiation,
			false
		);
		const auto vs_right = make_varseq(
			"a",
			{5, 6},
			"b",
			{7, 8},
			node_type_e::Arithmetic_Exponentiation,
			false
		);

		CHECK_VARIABLE_SEQUENCE_NODE_2(first, vs_left, vs_parent, vs_right);
	}
	{
		const auto& second = children.at(1);
		CHECK_VARIABLE_NODE(second, "c");
	}
}

TEST_CASE(
	"(d ^ [a_{1}_{2} ^ ... ^ b_{3}_{4}] ^ ... ^ [a_{5}_{6} ^ ... ^ b_{7}_{8}]) "
	"^ c"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& second_p = children.at(0);
		CHECK_EQ(
			second_p->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);
		DYNAMIC_CAST(
			exponentiation_p, ale::ast::ArithmeticExponentiationNode, second_p
		);
		CHECK_EQ(exponentiation_p->get_num_children(), 2);

		const auto& children_p = exponentiation_p->get_children();
		{
			const auto& first = children_p.at(0);
			CHECK_VARIABLE_NODE(first, "d");
		}
		{
			const auto& first = children_p.at(1);
			const auto vs_parent = make_varseq(
				"", {}, "", {}, node_type_e::Arithmetic_Exponentiation, false
			);
			const auto vs_left = make_varseq(
				"a",
				{1, 2},
				"b",
				{3, 4},
				node_type_e::Arithmetic_Exponentiation,
				false
			);
			const auto vs_right = make_varseq(
				"a",
				{5, 6},
				"b",
				{7, 8},
				node_type_e::Arithmetic_Exponentiation,
				false
			);

			CHECK_VARIABLE_SEQUENCE_NODE_2(first, vs_left, vs_parent, vs_right);
		}
	}
	{
		const auto& second = children.at(1);
		CHECK_VARIABLE_NODE(second, "c");
	}
}

TEST_CASE(
	"d ^ ([a_{1}_{2} ^ ... ^ b_{3}_{4}] ^ ... ^ [a_{5}_{6} ^ ... ^ b_{7}_{8}] "
	"^ c)"
)
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_arithmetic_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	DYNAMIC_CAST(
		exponentiation, ale::ast::ArithmeticExponentiationNode, m.node
	);
	CHECK_EQ(exponentiation->get_num_children(), 2);

	const auto& children = exponentiation->get_children();
	{
		const auto& first = children.at(0);
		CHECK_VARIABLE_NODE(first, "d");
	}
	{
		const auto& second_p = children.at(1);
		CHECK_EQ(
			second_p->get_node_type(), node_type_e::Arithmetic_Exponentiation
		);
		DYNAMIC_CAST(
			exponentiation_p, ale::ast::ArithmeticExponentiationNode, second_p
		);
		CHECK_EQ(exponentiation_p->get_num_children(), 2);

		const auto& children_p = exponentiation_p->get_children();
		{
			const auto& first = children_p.at(0);
			const auto vs_parent = make_varseq(
				"", {}, "", {}, node_type_e::Arithmetic_Exponentiation, false
			);
			const auto vs_left = make_varseq(
				"a",
				{1, 2},
				"b",
				{3, 4},
				node_type_e::Arithmetic_Exponentiation,
				false
			);
			const auto vs_right = make_varseq(
				"a",
				{5, 6},
				"b",
				{7, 8},
				node_type_e::Arithmetic_Exponentiation,
				false
			);

			CHECK_VARIABLE_SEQUENCE_NODE_2(first, vs_left, vs_parent, vs_right);
		}
		{
			const auto& second = children_p.at(1);
			CHECK_VARIABLE_NODE(second, "c");
		}
	}
}

MAIN_TESTS
