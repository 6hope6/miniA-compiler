#pragma once
#include "Everything.h"

std::vector<node*> breakIntoFunctions(node* ast) {
	std::vector<node*> functions;
	for (node* n : ast->children) {
		if (n->type == "Function") {
			functions.push_back(n);
		}
	}
	return functions;
}