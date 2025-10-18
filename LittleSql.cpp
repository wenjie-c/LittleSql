#include"LittleSql.hpp"
#include "sqlite3.h"
#include <cstddef>
#include <cstdio>
#include <string>
#include <sys/stat.h>
using namespace std;

const char * LittleSql::CREATE_TABLE =
"CREATE TABLE %s (%s);"; // First parameter is the table name, second are the columns.
const char * LittleSql::INSERT_TO_TABLE =
"INSERT INTO %s (%s) VALUES (%s);"; // First parameter is the table name, second are the columns, third are the values.
const char * LittleSql::SELECT_FROM_TABLE =
"SELECT * FROM %s ;"; // The only parameter is the table
const char * LittleSql::SELECT_SPECIFIC_FROM_TABLE =
"SELECT * FROM %s WHERE %s=%s;"; // The first parameter is the table, the second parameter is the specific column and the third parameter is the specific value.
const char * LittleSql::SELECT_CUSTOM_WHERE_FROM_TABLE =
"SELECT * FROM %s WHERE %s;"; // The first parameter is the table and the second parameter is the specific where statement.
const char * LittleSql::DELETE_FROM_TABLE =
"DELETE FROM %s WHERE %s=%s ;"; // The first parameter is the table name, the second parameter is the specific column, third parameter is the specific value
const char * LittleSql::UPDATE_IN_TABLE =
"UPDATE %s SET %s = %s WHERE %s=%s"; // the first parameter is the table, the second parameter is the specific column, the third parameter is the new value, fouth parameter is the identifier column name, last parameter is the specific identifier value

void LittleSql::log(bool logging)
{
	_logging = logging;
}

void LittleSql::createTable(char * columns)
{
    char  buffer[BUFFER_SIZE];
    char * errMsg;
    sprintf(buffer, CREATE_TABLE, _table.c_str(),columns);
    int rc = sqlite3_exec(db, buffer, NULL, 0, &errMsg);

    if(rc != SQLITE_OK)
    {
        cout << "Could not create the table " << _table << " with columns: " << columns << endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error when it was creating a table.");
    }
    if(_logging)cout << "Table " << _table << " was created successfully." << endl;
}

void LittleSql::insertRow(char * columns, char * values)
{
    char buffer[BUFFER_SIZE];
    char * errMsg;

    sprintf(buffer, INSERT_TO_TABLE, _table.c_str(), columns, values);
    int rc = sqlite3_exec(db, buffer, NULL, 0, &errMsg);
    
    if(rc != SQLITE_OK)
    {
        cout << "Could not insert into the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error when it was inserting into the table.");
    }
    if(_logging)cout << "Successfully inserted." << endl;
}

void LittleSql::deleteRow(char * identifier, char * identifierValue)
{
    char buffer[BUFFER_SIZE];
    char * errMsg;
    sprintf(buffer, DELETE_FROM_TABLE,_table.c_str(), identifier, identifierValue);
    int rc = sqlite3_exec(db, buffer, NULL, 0, &errMsg);

    if(rc != SQLITE_OK)
    {
        cout << "Could not delete from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on deleting.");
    }
    if(_logging)cout << "Successfully deleted." << endl;
}

void LittleSql::updateRow(char * column, char * value, char * identifier, char * identifierValue)
{
    char buffer[BUFFER_SIZE];
    char * errMsg;

    sprintf(buffer, UPDATE_IN_TABLE,_table.c_str(), column, value, identifier, identifierValue);
    int rc = sqlite3_exec(db, buffer, NULL, 0, &errMsg);

    if(rc != SQLITE_OK)
    {
        cout << "Could not update the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on updating.");
    }
    if(_logging)cout << "Successfully updated." << endl;
}

vector<vector<string>> LittleSql::selectAll()
{
    vector<vector<string>> res;

    char buffer[BUFFER_SIZE];
    char * errMsg;

    sprintf(buffer, SELECT_FROM_TABLE,_table.c_str());
    int rc = sqlite3_exec(db, buffer, callback, (void *) &res, &errMsg);
    if(rc != SQLITE_OK)
    {
        cout << "Could not select from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on selecting.");
    }
    return res;
}

int LittleSql::callback(void * data, int argc, char ** argv, char ** azColName)
{
    vector<vector<string>> * res = (vector<vector<string>>*) data;
    vector<string> buffer;
    for(int i = 0; i < argc; i++)
    {
        string value(argv[i]);
        buffer.push_back(value);
    }
    res->push_back(buffer);
    return 0;
}

void LittleSql::printAll()
{
    char buffer[BUFFER_SIZE];
    char * errMsg;
    
    sprintf(buffer, SELECT_FROM_TABLE,_table.c_str());
    int rc = sqlite3_exec(db, buffer, printCallback, 0, &errMsg);
    if(rc != SQLITE_OK)
    {
        cout << "Could not select from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on selecting.");
    }
}

int LittleSql::printCallback(void * data, int argc, char ** argv, char ** azColName)
{
    for(int i = 0; i < argc; i++)
    {
        printf("%s : %s\n", azColName[i],argv[i]);
    }
    return 0;
}

vector<string> LittleSql::select(char * column, char * value)
{
    vector<vector<string>> res;

    char buffer[BUFFER_SIZE];
    char * errMsg;

    sprintf(buffer, SELECT_SPECIFIC_FROM_TABLE,_table.c_str(),column,value);
    int rc = sqlite3_exec(db, buffer, callback, (void *) &res, &errMsg);
    if(rc != SQLITE_OK)
    {
        cout << "Could not select from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on selecting.");
    }
    return res[0];
}

vector<string> LittleSql::select(char * customWhere)
{
    vector<vector<string>> res;

    char buffer[BUFFER_SIZE];
    char * errMsg;

    sprintf(buffer, SELECT_CUSTOM_WHERE_FROM_TABLE,_table.c_str(),customWhere);
    int rc = sqlite3_exec(db, buffer, callback, (void *) &res, &errMsg);
    if(rc != SQLITE_OK)
    {
        cout << "Could not select from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on selecting.");
    }
    return res[0];
}

int LittleSql::customTransaction(char * statement)
{
    char * errMsg;

    int rc = sqlite3_exec(db, statement, NULL, 0, &errMsg);
    if(rc != SQLITE_OK)
    {
        cout << "Could not select from the table."<< endl;
        cout << "Error: " << errMsg << endl;
        sqlite3_free(errMsg);
        throw SqlException("Error on selecting.");
    }
    return rc;
}

void LittleSql::close()
{
    sqlite3_close(db);
}


bool LittleSql::doesFileExists(const char * path)
{
    FILE *file;
file= fopen(path, "r");
    if(file != NULL)
    {
        fclose(file);
        return true;
    }
    return false;
}


/*
bool LittleSql::doesFileExists(const char * path)
{
    struct stat buffer;
    return (stat(path,&buffer) == 0);
}
*/
