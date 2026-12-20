#include <iostream>
#include <stdexcept>

#include "sql_query_builder.h"

int main() {
	sql_query::SqlSelectQueryBuilder query_builder;
	try {
		query_builder.AddColumns({ "name", "phone" });
		query_builder.AddFrom("students");
		query_builder.AddWhere({ {"id","42"},{"name","John"} });
		std::cout << query_builder.BuildQuery() << "\n";
	}
	catch (const std::exception& ex) {
		std::cout << "Error: " << ex.what() << "\n";
		return 1;
	}
	catch (...) {
		std::cout << "Unknown error " << "\n";
		return 2;
	}
	return 0;
}