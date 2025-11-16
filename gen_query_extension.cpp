#include <string>
#include <format>
#include <ai/openai.h>

using namespace std;

const string OPENAI_API_KEY = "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";

string get_ai_output(string prompt) {
    auto client1 = ai::openai::create_client(OPENAI_API_KEY);
    ai::GenerateOptions options;
    options.model = ai::openai::models::kGpt4o;
    options.prompt = prompt;

    auto result = client1.generate_text(options);
    
    string output = "No result1";
    if (result) {
        output = result.text;
    }
    return output;
}

extern "C" {
    #include <postgres.h>
    #include <executor/spi.h>
    #include "utils/builtins.h"

    PG_MODULE_MAGIC;

    string get_table_columns(string schema, string table) {
        string columns = "\tColumns\n";

        SPI_connect();
        string command = (
            "select \"column_name\", \"data_type\" from information_schema.columns "
            "where \"table_schema\" = '" + schema + "' "
            "and \"table_name\" = '" + table + "'"
        );
        int ret = SPI_exec(command.data(), 0);

        if (ret > 0 && SPI_tuptable != NULL)
        {
            SPITupleTable *tuptable = SPI_tuptable;
            TupleDesc tupdesc = tuptable->tupdesc;
            for (int j = 0; j < SPI_processed; j++)
            {
                HeapTuple tuple = tuptable->vals[j];
                columns.append("\t\t").append(SPI_getvalue(tuple, tupdesc, 1)).append(" [").append(SPI_getvalue(tuple, tupdesc, 2)).append("]\n");
            }
        }

        SPI_finish();
        return columns;
    }

    string get_all_tables() {
        string result = "";

        SPI_connect();
        int ret = SPI_exec(
            (
                "select \"table_schema\", \"table_name\" from information_schema.tables "
                "where \"table_schema\" not in ('pg_catalog', 'information_schema')"
            ),
            10
        );

        if (ret > 0 && SPI_tuptable != NULL)
        {
            SPITupleTable *tuptable = SPI_tuptable;
            TupleDesc tupdesc = tuptable->tupdesc;
            //     (INFO, "EXECQ: %s", buf);elog

            for (int j = 0; j < SPI_processed; j++)
            {
                HeapTuple tuple = tuptable->vals[j];
                string schema = SPI_getvalue(tuple, tupdesc, 1);
                string table = SPI_getvalue(tuple, tupdesc, 2);
                result.append(schema).append(".").append(table).append("\n");
                string tableColumns = get_table_columns(schema, table);
                result.append(tableColumns).append("\n\n");
            }
        }

        SPI_finish();
        return result;
    }


    Datum gen_query(PG_FUNCTION_ARGS) {
        string input = text_to_cstring(PG_GETARG_TEXT_PP(0));
        string tableInfo = get_all_tables();
        string prompt = (
            "You are an SQL expert. "
            "You are given an human readable input and you need to generate a PostgreSQL query. "
            "You are also given a list of tables and information about the columns in each table. "
            "\n\nINPUT\n" + input + ""
            "\n\nTABLES\n" + tableInfo + ""
            "\n\nTASK\nPlease generate an appropriate PostgresSQL query for the INPUT given above, using the TABLES provided. "
            "Output only the query and nothing else."
            "\n\nOUTPUT:"
        );
        elog(INFO, "PROMPT: %s", prompt.data());
        // text* output = cstring_to_text("s.data()");

        try {
            string response = get_ai_output(prompt);
            text* output = cstring_to_text(response.data());
            PG_RETURN_TEXT_P(output);
        }
        catch (const std::runtime_error& e) {
            // Handle std::runtime_error
            elog(ERROR, "Error: %s", e.what());
        }
        catch (int error_code) {
            // Handle integer exceptions
            elog(ERROR, "Error Code: %i", error_code);
        }
        catch (...) {
            // Catch-all block for any unhandled exceptions (should be the last catch block)
            elog(ERROR, "Unknown error");
        }
        PG_RETURN_TEXT_P(cstring_to_text("No result"));
    }

    PG_FUNCTION_INFO_V1(gen_query);
}