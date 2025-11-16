-- gen_query_extension--1.0.0.sql

-- Create the SQL function
CREATE OR REPLACE FUNCTION pg_gen_query(text)
    RETURNS text AS 'gen_query_extension', 'gen_query'
    LANGUAGE C STRICT;

-- Grant execute permission to public (change to appropriate roles if needed)
GRANT EXECUTE ON FUNCTION pg_gen_query(text) TO PUBLIC;