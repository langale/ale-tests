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

#if defined DEBUG
#include <cassert>
#endif
#include <print>

#include "pugixml.hpp"

#include <ale/ast/Node.hpp>
#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/utils/make_node.hpp>
#include <ale/ast/utils/node_is_type.hpp>
#include <ale/ast/NAryNode.hpp>
#include <ale/ast/TernaryNode.hpp>
#include <ale/ast/BinaryNode.hpp>
#include <ale/ast/UnaryNode.hpp>

#include <ale/ast/utils/node_type_to_string.hpp>

#include <tests/parser/tester_xml/src/tag_functions.hpp>
#include <tests/parser/tester_xml/src/set_attributes.hpp>

namespace tester {

#define DYNAMIC_CAST(var, type, N)                                             \
	auto var = dynamic_cast<ale::ast::type *>(N.get());

[[nodiscard]] std::unique_ptr<ale::ast::Node>
make_root(const pugi::xml_node& node)
{
	const auto node_type = node.find_attribute(find_type).as_string();

	const std::optional<ale::ast::node_type_e> type_w =
		ale::ast::string_to_node_type(node_type);

	if (not type_w.has_value()) {
		std::println("    Error: node type '{}' is invalid.", node_type);
		return nullptr;
	}

	auto n = ale::ast::make_node_from_type(*type_w);
	set_attributes(node, n);
	return n;
}

[[nodiscard]] std::unique_ptr<ale::ast::Node>
construct_tree(const pugi::xml_node& node)
{
	auto n = make_root(node);
	if (n == nullptr) {
		return nullptr;
	}

	const auto t = n->get_node_type();

	if (ale::ast::is_node_n_ary(t)) {
		DYNAMIC_CAST(nn, NAryNode, n);
		for (const auto& child : node.children()) {
			auto subtree = construct_tree(child);
			nn->push_node(std::move(subtree), false);
		}
	}
	else if (ale::ast::is_node_ternary(t)) {
		size_t num_children = 0;

		DYNAMIC_CAST(nn, TernaryNode, n);
		for (const auto& child : node.children()) {
			auto subtree = construct_tree(child);
#if defined DEBUG
			assert(subtree != nullptr);
#endif

			if (num_children == 0) {
				nn->set_first_child(std::move(subtree));
			}
			else if (num_children == 1) {
				nn->set_second_child(std::move(subtree));
			}
			else if (num_children == 2) {
				nn->set_third_child(std::move(subtree));
			}

			++num_children;
		}
#if defined DEBUG
		assert(num_children <= 3);
#endif
	}
	else if (ale::ast::is_node_binary(t)) {
		size_t num_children = 0;

		DYNAMIC_CAST(nn, BinaryNode, n);
		for (const auto& child : node.children()) {
			auto subtree = construct_tree(child);
#if defined DEBUG
			assert(subtree != nullptr);
#endif

			if (num_children == 0) {
				nn->set_left_child(std::move(subtree));
			}
			else if (num_children == 1) {
				nn->set_right_child(std::move(subtree));
			}

			++num_children;
		}

#if defined DEBUG
		assert(num_children <= 2);
#endif
	}
	else if (ale::ast::is_node_unary(t)) {
		size_t num_children = 0;

		DYNAMIC_CAST(nn, UnaryNode, n);
		for (const auto& child : node.children()) {
			auto subtree = construct_tree(child);
#if defined DEBUG
			assert(subtree != nullptr);
#endif

			if (num_children == 0) {
				nn->set_child(std::move(subtree));
			}

			++num_children;
		}

#if defined DEBUG
		assert(num_children <= 1);
#endif
	}
	else if (ale::ast::is_node_zeroary(t)) {
		size_t num_children = 0;
		for (const auto& _ : node.children()) {
			++num_children;
		}
#if defined DEBUG
		assert(num_children == 0);
#endif
	}

	return n;
}

} // namespace tester
