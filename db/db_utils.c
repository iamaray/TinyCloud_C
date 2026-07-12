// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>

// #include "models.h"

// // implements a hashtable on top of a given CSV file
// // implements utility functions for accessing elements

// static DataTable *create_dt_from_csv(char *csv_path)
// {
//     // creates a table from the contents of a CSV file
//     // first col is always the index (offset)
//     // second col is always the key
//     // | offset | key | ...
// }

// static HashTable *create_ht_from_dt(DataTable *dt)
// {
//     // creates a hashtable with the contents of a DataTable
//     // the first column is always treated as the index
//     // the second column is always treated as the key
//     // this table maps key -> index
// }

// DB *create_db_from_csv(char *csv_path)
// {
//     // creates a DB struct
//     // DataTable *dt = create_dt_from_csv(csv_path);
//     // HashTable *ht = create_ht_from_dt(dt);
// }