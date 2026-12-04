#ifndef CSV_LOOKUP_H
#define CSV_LOOKUP_H
/* Negative results from CSV key-to-value lookups. */
enum CsvLookupError {
    CSV_LOOKUP_OPEN_FAILED = -1,
    CSV_LOOKUP_NOT_FOUND = -2,
    CSV_LOOKUP_MISSING_KEY = -3,
    CSV_LOOKUP_NULL_QUERY = -4
};
#endif
