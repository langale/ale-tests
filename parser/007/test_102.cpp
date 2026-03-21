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
 * MERCHANTABILITY and FITNESS FOR A PARTICULAR PURPOSE.  See the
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
#include <ale/lexer/TokenVector.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>

using namespace std::literals::string_view_literals;

TEST_CASE("(true and a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv};
	const StringVec types{bool_type, var_type};
	const IntVec num_children{0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(a and false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, false};
	const StringVec types{var_type, bool_type};
	const IntVec num_children{0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(true and a) and false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, var_type, bool_type};
	const IntVec num_children{0, 0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("true and (a and false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, var_type, bool_type};
	const IntVec num_children{0, 0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(true and a_{1}) and false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, subvar_type, bool_type};
	const IntVec num_children{0, 1, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("true and (a_{1} and false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, subvar_type, bool_type};
	const IntVec num_children{0, 1, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(true and a_{1}_{2}) and false")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, subvar_type, bool_type};
	const IntVec num_children{0, 2, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("true and (a_{1}_{2} and false)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{true, "a"sv, false};
	const StringVec types{bool_type, subvar_type, bool_type};
	const IntVec num_children{0, 2, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

//

TEST_CASE("(2 and a)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{2ull, "a"sv};
	const StringVec types{uint_type, var_type};
	const IntVec num_children{0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(a and 2)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{"a"sv, 2ull};
	const StringVec types{var_type, uint_type};
	const IntVec num_children{0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(2 and a) and 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{2ull, "a"sv, 3ull};
	const StringVec types{uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("2 and (a and 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{2ull, "a"sv, 3ull};
	const StringVec types{uint_type, var_type, uint_type};
	const IntVec num_children{0, 0, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(2 and a_{1}) and 3")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{2ull, "a"sv, 3ull};
	const StringVec types{uint_type, subvar_type, uint_type};
	const IntVec num_children{0, 1, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("2 and (a_{1} and 3)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{2ull, "a"sv, 3ull};
	const StringVec types{uint_type, subvar_type, uint_type};
	const IntVec num_children{0, 1, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("(3 and a_{1}_{2}) and 4")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{3ull, "a"sv, 4ull};
	const StringVec types{uint_type, subvar_type, uint_type};
	const IntVec num_children{0, 2, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

TEST_CASE("3 and (a_{1}_{2} and 4)")
{
	ALE_TEST_CASE_BUILD_AST(v, ale::parser::parse_boolean_expression);
	REQUIRE(ale::parser::result_is_matched_rule(res));

	auto m = std::move(std::get<MatchedRule>(res));
	REQUIRE_NE(m.node, nullptr);
	REQUIRE_EQ(m.next_token, v.size());

	const ValVec vals{3ull, "a"sv, 4ull};
	const StringVec types{uint_type, subvar_type, uint_type};
	const IntVec num_children{0, 2, 0};
	CHECK_AND(m.node, types, vals, num_children);
}

MAIN_TESTS
