#include<iostream>
#include<string>
#include<exception>
#include<functional>
#include<vector>
#include"sqlite3.h"

using namespace std;
#define BUFFER_SIZE 1024

#ifndef LITTLESQL_HPP
#define LITTLESQL_HPP

class SqlException : public std::exception
{
    public:
    SqlException(const char * message) : message(message) {}
    virtual const char *what() const throw()
    {
        return message;
    }

    const char *message;
};

class LittleSql 
{
    public:
    /**
     * @brief Construct a new Little Sql object
     * 
     * @param path Path of the database.
     * @param table Table name.
     * @param output Specifies if we had to create the table.
     * @param logging Specify if we want console logs, it doesn't affect to error logs.
     */
    LittleSql(const char * path, const char * table, int * output = NULL, const bool logging = false) : _table(table) , _logging(logging)
    {
        if(doesFileExists(path))
        {
            if(_logging)cout << "Database " << path << " exists, reading it..." << endl;
            if(sqlite3_open(path, &db))
            {
                cout << "Database could not be opened. " <<endl;
                throw SqlException(sqlite3_errmsg(db));
            }
            else if(_logging)cout << "Database is opened successfuly." << endl;
            if(output != NULL) *output = 0;
        }
        else
        {
            if(_logging)cout << "Databse doesn't exist! Creating a new one..." << endl;
            sqlite3_open(path, &db);
            if(_logging)cout << "It is created. But now it is empty so please create a new table." << endl;
            if(output != NULL) *output = 1;
        }
        
    }

    void log(bool logging = false);

    void createTable(char * columns);
    void insertRow(char * columns, char * values);
    void deleteRow(char * identifier, char * identifierValue);
    void updateRow(char * column, char * value, char * identifier, char * identifierValue);
    vector<vector<string>> selectAll();
    void printAll();
    /**
     * @brief Custom callback to be passed to run the statement.
     * 
     * @return int 
     */

    /**
     * @brief Select a specific row which columns matches the value.
     * 
     * @param column 
     * @param value The specific value.
     * @return vector<string> 
     */
    vector<string> select(char * column, char * value);

    /**
     * @brief Select a specific row with a custom where statement.
     * 
     * @param customWhere The custom where statement
     * @return vector<string> 
     */
    vector<string> select(char * customWhere);

    /**
     * @brief Query with custom statement without error throwing.
     * 
     * @param statement The custom statement.
     * @return int 
     */
    int customTransaction(char * statement);

    void close();

    private:
    sqlite3 * db;
    string _table;
    bool _logging;
    static const char * CREATE_TABLE;
    static const char * INSERT_TO_TABLE;
    static const char * SELECT_FROM_TABLE;
    static const char * SELECT_SPECIFIC_FROM_TABLE;
    static const char * SELECT_CUSTOM_WHERE_FROM_TABLE;
    static const char * DELETE_FROM_TABLE;
    static const char * UPDATE_IN_TABLE;

    /**
     * @brief Callback function used for selecting rows.
     * 
     * @param data Data provided in the 4th argument of sqlite3_exec().
     * @param argc The number of columns in row.
     * @param argv An array of strings representing fields in the row.
     * @param azColName An array of strings representing columns names.
     * @return int 
     */
    static int callback(void * data, int argc, char ** argv, char ** azColName);
    static int printCallback(void * data, int argc, char ** argv, char ** azColName);
    bool doesFileExists(const char * path);
};

#endif LITTLESQL_HPP
