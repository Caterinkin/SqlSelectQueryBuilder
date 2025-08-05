#include <iostream>
#include "sql_query_builder.h"

int main()
{
    try 
    {
        SqlSelectQueryBuilder query_builder;
        query_builder.AddColumn("name").AddColumn("phone");
        query_builder.AddFrom("students");
        query_builder.AddWhere("id", "42").AddWhere("name", "John");

        std::string query = query_builder.BuildQuery();
        std::cout << "Generated query: " << query << std::endl;

        if (query != "SELECT name, phone FROM students WHERE id=42 AND name=John;")
        {
            std::cerr << "Error: Generated query doesn't match expected format" << std::endl;
            return 1;
        }

        // Дополнительные тесты
        SqlSelectQueryBuilder query_builder2;
        query_builder2.AddFrom("users");
        std::cout << "Query with default columns: " << query_builder2.BuildQuery() << std::endl;

        SqlSelectQueryBuilder query_builder3;
        query_builder3.AddColumn("id").AddColumn("login");
        query_builder3.AddFrom("accounts");
        query_builder3.AddWhere("active", "1");
        std::cout << "Another query: " << query_builder3.BuildQuery() << std::endl;

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}