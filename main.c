#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef MARKET_H
#define MARKET_H

#define MAX_TICKER 11
#define MAX_NAME 51
#define MAX_SECTOR 31

typedef struct QuoteNode {
    int day;
    float open;
    float high;
    float low;
    float close;
    int volume;
    struct QuoteNode* next;
} QuoteNode;

typedef struct CompanyNode {
    char ticker[MAX_TICKER];
    char name[MAX_NAME];
    char sector[MAX_SECTOR];
    int quotes_count;
    QuoteNode* quotes_head;
    struct CompanyNode* next;
} CompanyNode;

typedef struct {
    CompanyNode* companies_head;
    int company_count;
} Market;

#define PRINT_OK()                  printf("OK\n")
#define PRINT_ERROR(code)           printf("ERROR %d\n", code)
#define PRINT_ERROR_PANDORA()       printf("ERROR PANDORA\n")
#define PRINT_COMPANIES_HEADER(n)   printf("COMPANIES %d\n", n)
#define PRINT_COMPANY(t, n, s, c)   printf("%s;%s;%s;%d\n", t, n, s, c)
#define PRINT_QUOTES_HEADER(t, n)   printf("QUOTES %s %d\n", t, n)
#define PRINT_QUOTE(d, c)           printf("%08d;%.2f\n", d, c)
#define PRINT_REMOVED(n)            printf("REMOVED %d\n", n)
#define PRINT_BANKRUPT(n)           printf("REMOVED %s\n", n)
#define PRINT_SUGGEST_HEADER(n)     printf("SUGGESTION %d\n", n)
#define PRINT_SUGGESTION(t, q)      printf("%s;%d\n", t, q)

#endif

typedef struct {
    CompanyNode* company;
    double metric;
} Candidate;

// PROTOTIPOS
static void free_market(Market* m);
static int  erroetermina(int id, Market* m);

// ERROS
static int erroetermina(int id, Market* m)
{
    PRINT_ERROR(id);
    free_market(m);
    exit(0);
    return 0;
}

// FREE
static void free_quotes(QuoteNode* head)
{
    QuoteNode* cur = head;
    while (cur != NULL) {
        QuoteNode* nx = cur->next;
        free(cur);
        cur = nx;
    }
}

static void free_market(Market* m)
{
    CompanyNode* cur;
    if (m == NULL) return;
    cur = m->companies_head;
    while (cur != NULL) {
        CompanyNode* nx = cur->next;
        free_quotes(cur->quotes_head);
        free(cur);
        cur = nx;
    }
    m->companies_head = NULL;
    m->company_count = 0;
}

// STRING HELPERS
static void rstrip(char* str)
{
    if (str == NULL) return;
    size_t len = strlen(str);
    while (len > 0) {
        char last = str[len - 1];
        if (last == '\n' || last == '\r') {
            str[len - 1] = '\0';
            len--;
        } else {
            break;
        }
    }
}

static int is_uint(const char* str)
{
    if (str == NULL || str[0] == '\0') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') return 0;
    }
    return 1;
}

static int is_ufloat(const char* str)
{
    int dot_count = 0;
    int num_digits = 0;
    
    if (str == NULL || str[0] == '\0') return 0;
    
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c == '.') {
            dot_count++;
            if (dot_count > 1) return 0;
        } else if (c >= '0' && c <= '9') {
            num_digits++;
        } else {
            return 0;
        }
    }
    return num_digits > 0;
}

// EMPRESAS
static CompanyNode* find_company(Market* m, const char* ticker)
{
    CompanyNode* current = m->companies_head;
    while (current != NULL) {
        if (strcmp(current->ticker, ticker) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

static CompanyNode* insert_company(Market* m, const char* ticker, const char* name, const char* sector)
{
    CompanyNode** link_ptr;
    CompanyNode* new_node;

    if (strlen(ticker) >= MAX_TICKER) return NULL;
    if (strlen(name)   >= MAX_NAME)   return NULL;
    if (strlen(sector) >= MAX_SECTOR) return NULL;

    link_ptr = &m->companies_head;
    while (*link_ptr != NULL) {
        int cmp_result = strcmp((*link_ptr)->ticker, ticker);
        if (cmp_result == 0) return NULL;
        if (cmp_result > 0) break;
        link_ptr = &(*link_ptr)->next;
    }

    new_node = (CompanyNode*) malloc(sizeof(CompanyNode));
    if (new_node == NULL) { erroetermina(0, m); return NULL; }

    strcpy(new_node->ticker, ticker);
    strcpy(new_node->name, name);
    strcpy(new_node->sector, sector);
    new_node->quotes_count = 0;
    new_node->quotes_head = NULL;
    new_node->next = *link_ptr;
    *link_ptr = new_node;
    m->company_count++;
    return new_node;
}

static int remove_company_ptr(Market* m, CompanyNode* target)
{
    CompanyNode** current_ptr = &m->companies_head;
    while (*current_ptr != NULL) {
        if (*current_ptr == target) {
            CompanyNode* to_delete = *current_ptr;
            *current_ptr = to_delete->next;
            free_quotes(to_delete->quotes_head);
            free(to_delete);
            m->company_count--;
            return 1;
        }
        current_ptr = &(*current_ptr)->next;
    }
    return 0;
}

// FALENCIA
static int is_bankrupt(CompanyNode* company)
{
    int total_quotes;
    int skip_count;
    int remaining_checks;
    QuoteNode* quote_ptr;
    QuoteNode* previous_quote;

    if (company == NULL || company->quotes_count < 6) return 0;
    
    total_quotes = company->quotes_count;
    skip_count = total_quotes - 6;
    quote_ptr = company->quotes_head;
    
    for (int i = 0; i < skip_count && quote_ptr != NULL; i++) {
        quote_ptr = quote_ptr->next;
    }
    
    previous_quote = quote_ptr;
    if (previous_quote == NULL) return 0;
    
    quote_ptr = quote_ptr->next;
    remaining_checks = 5;
    
    while (quote_ptr != NULL && remaining_checks > 0) {
        if (!(previous_quote->close > quote_ptr->close)) return 0;
        previous_quote = quote_ptr;
        quote_ptr = quote_ptr->next;
        remaining_checks--;
    }
    
    return remaining_checks == 0 ? 1 : 0;
}

/* announce=1: imprime header MARKET.PURGE.BANKRUPT antes do REMOVED. */
static void check_and_handle_bankrupt(Market* m, CompanyNode* company, int announce)
{
    if (company == NULL) return;
    if (is_bankrupt(company)) {
        if (announce) printf("MARKET.PURGE.BANKRUPT\n");
        PRINT_BANKRUPT(company->ticker);
        remove_company_ptr(m, company);
    }
}

// INSERT/UPDATE COTACAO
static int upsert_quote(Market* m, CompanyNode* company, int day,
                        float open, float high, float low, float close, int volume)
{
    QuoteNode** link_ptr;
    QuoteNode* new_quote;

    if (company == NULL) return -1;

    link_ptr = &company->quotes_head;
    while (*link_ptr != NULL) {
        if ((*link_ptr)->day == day) {
            (*link_ptr)->close = (*link_ptr)->close * 0.99f;
            return 1;
        }
        if ((*link_ptr)->day > day) break;
        link_ptr = &(*link_ptr)->next;
    }

    new_quote = (QuoteNode*) malloc(sizeof(QuoteNode));
    if (new_quote == NULL) { erroetermina(0, m); return -1; }
    new_quote->day = day;
    new_quote->open = open;
    new_quote->high = high;
    new_quote->low  = low;
    new_quote->close = close;
    new_quote->volume = volume;
    new_quote->next = *link_ptr;
    *link_ptr = new_quote;
    company->quotes_count++;
    return 1;
}

// PARSER CSV
static int split_semicolon(char* line, char* fields[], int max_fields)
{
    int field_count = 0;
    char* current_char = line;
    if (*current_char == '\0') return 0;
    fields[field_count++] = current_char;
    while (*current_char != '\0') {
        if (*current_char == ';') {
            *current_char = '\0';
            if (field_count < max_fields) {
                fields[field_count++] = current_char + 1;
            } else {
                return -1;
            }
        }
        current_char++;
    }
    return field_count;
}

// LOAD CSV
static int load_csv(Market* m, const char* filepath)
{
    FILE* file_handle;
    char line_buffer[1024];

    file_handle = fopen(filepath, "r");
    if (file_handle == NULL) return 0;

    while (fgets(line_buffer, sizeof(line_buffer), file_handle) != NULL) {
        char working_copy[1024];
        char* field_array[16];
        int num_fields;

        rstrip(line_buffer);
        if (line_buffer[0] == '\0') continue;

        strcpy(working_copy, line_buffer);
        num_fields = split_semicolon(working_copy, field_array, 16);
        if (num_fields <= 0) continue;

        if (strcmp(field_array[0], "C") == 0) {
            const char* ticker_sym;
            const char* company_name;
            const char* sector_name;
            CompanyNode* existing_company;

            if (num_fields != 4) { fclose(file_handle); erroetermina(0, m); }
            ticker_sym = field_array[1];
            company_name   = field_array[2];
            sector_name = field_array[3];
            if (*ticker_sym == '\0' || *company_name == '\0' || *sector_name == '\0') {
                fclose(file_handle); erroetermina(0, m);
            }
            existing_company = find_company(m, ticker_sym);
            if (existing_company == NULL) {
                insert_company(m, ticker_sym, company_name, sector_name);
            }
        } else if (strcmp(field_array[0], "Q") == 0) {
            const char* ticker_sym;
            int quote_day;
            float price_open, price_high, price_low, price_close;
            int trade_volume;
            CompanyNode* target_company;

            if (num_fields != 8) { fclose(file_handle); erroetermina(0, m); }
            ticker_sym = field_array[1];
            if (!is_uint(field_array[2]))  { fclose(file_handle); erroetermina(0, m); }
            if (!is_ufloat(field_array[3])){ fclose(file_handle); erroetermina(0, m); }
            if (!is_ufloat(field_array[4])){ fclose(file_handle); erroetermina(0, m); }
            if (!is_ufloat(field_array[5])){ fclose(file_handle); erroetermina(0, m); }
            if (!is_ufloat(field_array[6])){ fclose(file_handle); erroetermina(0, m); }
            if (!is_uint(field_array[7]))  { fclose(file_handle); erroetermina(0, m); }

            quote_day    = atoi(field_array[2]);
            price_open   = (float) atof(field_array[3]);
            price_high   = (float) atof(field_array[4]);
            price_low    = (float) atof(field_array[5]);
            price_close  = (float) atof(field_array[6]);
            trade_volume = atoi(field_array[7]);

            target_company = find_company(m, ticker_sym);
            if (target_company == NULL) continue;
            upsert_quote(m, target_company, quote_day, price_open, price_high, price_low, price_close, trade_volume);
            check_and_handle_bankrupt(m, target_company, 0);
        } else {
            fclose(file_handle);
            erroetermina(0, m);
        }
    }

    fclose(file_handle);
    return 1;
}

//TOKENIZE STDIN
static int tokenize_spaces(char* input_line, char* token_array[], int max_tokens)
{
    int token_count = 0;
    char* char_ptr = input_line;
    while (*char_ptr == ' ') char_ptr++;
    if (*char_ptr == '\0') return 0;
    token_array[token_count++] = char_ptr;
    while (*char_ptr != '\0') {
        if (*char_ptr == ' ') {
            *char_ptr = '\0';
            char_ptr++;
            while (*char_ptr == ' ') char_ptr++;
            if (*char_ptr == '\0') break;
            if (token_count >= max_tokens) return -1;
            token_array[token_count++] = char_ptr;
        } else {
            char_ptr++;
        }
    }
    return token_count;
}

/* ============== COMANDOS ============== */
static void cmd_load(Market* m, int num_tokens, char* token_array[])
{
    if (num_tokens != 2) erroetermina(0, m);
    if (load_csv(m, token_array[1])) {
        PRINT_OK();
    } else {
        erroetermina(1, m);
    }
}

static void cmd_company_list(Market* m, int num_tokens)
{
    CompanyNode* current_company;
    if (num_tokens != 1) erroetermina(0, m);
    PRINT_COMPANIES_HEADER(m->company_count);
    current_company = m->companies_head;
    while (current_company != NULL) {
        PRINT_COMPANY(current_company->ticker, current_company->name, current_company->sector, current_company->quotes_count);
        current_company = current_company->next;
    }
}

static void cmd_quote_list(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    CompanyNode* target_company;

    if (num_tokens < 3) erroetermina(0, m);
    ticker_symbol = token_array[1];
    target_company = find_company(m, ticker_symbol);
    if (target_company == NULL) erroetermina(2, m);

    if (strcmp(token_array[2], "ALL") == 0) {
        QuoteNode* quote_node;
        if (num_tokens != 3) erroetermina(0, m);
        PRINT_QUOTES_HEADER(target_company->ticker, target_company->quotes_count);
        quote_node = target_company->quotes_head;
        while (quote_node != NULL) {
            PRINT_QUOTE(quote_node->day, quote_node->close);
            quote_node = quote_node->next;
        }
    } else if (strcmp(token_array[2], "RANGE") == 0) {
        int start_day, end_day, temp, count;
        QuoteNode* quote_node;
        if (num_tokens != 5) erroetermina(0, m);
        if (!is_uint(token_array[3]) || !is_uint(token_array[4])) erroetermina(0, m);
        start_day = atoi(token_array[3]);
        end_day = atoi(token_array[4]);
        if (start_day > end_day) { temp = start_day; start_day = end_day; end_day = temp; }
        count = 0;
        for (quote_node = target_company->quotes_head; quote_node != NULL; quote_node = quote_node->next) {
            if (quote_node->day >= start_day && quote_node->day <= end_day) count++;
        }
        PRINT_QUOTES_HEADER(target_company->ticker, count);
        for (quote_node = target_company->quotes_head; quote_node != NULL; quote_node = quote_node->next) {
            if (quote_node->day >= start_day && quote_node->day <= end_day) PRINT_QUOTE(quote_node->day, quote_node->close);
        }
    } else {
        erroetermina(0, m);
    }
}

static void cmd_quote_add(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    int quote_day, trade_volume;
    float price_open, price_high, price_low, price_close;
    CompanyNode* target_company;

    if (num_tokens != 8) erroetermina(3, m);
    ticker_symbol = token_array[1];
    if (!is_uint(token_array[2]))  erroetermina(3, m);
    if (!is_ufloat(token_array[3])) erroetermina(3, m);
    if (!is_ufloat(token_array[4])) erroetermina(3, m);
    if (!is_ufloat(token_array[5])) erroetermina(3, m);
    if (!is_ufloat(token_array[6])) erroetermina(3, m);
    if (!is_uint(token_array[7]))  erroetermina(3, m);

    quote_day    = atoi(token_array[2]);
    price_open   = (float) atof(token_array[3]);
    price_high   = (float) atof(token_array[4]);
    price_low    = (float) atof(token_array[5]);
    price_close  = (float) atof(token_array[6]);
    trade_volume = atoi(token_array[7]);

    /* Validacao OHLC: high deve ser maximo, low deve ser minimo */
    if (price_high < price_open || price_high < price_close || price_high < price_low) erroetermina(3, m);
    if (price_low > price_open || price_low > price_close)                 erroetermina(3, m);

    target_company = find_company(m, ticker_symbol);
    if (target_company == NULL) erroetermina(3, m);

    upsert_quote(m, target_company, quote_day, price_open, price_high, price_low, price_close, trade_volume);
    PRINT_OK();
    check_and_handle_bankrupt(m, target_company, 1);
}

static void cmd_quote_remove(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    int target_day;
    CompanyNode* target_company;
    QuoteNode** quote_link;

    if (num_tokens != 3) erroetermina(0, m);
    if (!is_uint(token_array[2])) erroetermina(0, m);
    ticker_symbol = token_array[1];
    target_day = atoi(token_array[2]);

    target_company = find_company(m, ticker_symbol);
    if (target_company == NULL) erroetermina(3, m);

    quote_link = &target_company->quotes_head;
    while (*quote_link != NULL) {
        if ((*quote_link)->day == target_day) {
            QuoteNode* to_delete = *quote_link;
            *quote_link = to_delete->next;
            free(to_delete);
            target_company->quotes_count--;
            PRINT_OK();
            return;
        }
        quote_link = &(*quote_link)->next;
    }
    /* Dia nao existe: idempotente, dizemos OK em vez de erro. */
    PRINT_OK();
}

static void cmd_quote_remove_range(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    int start_day, end_day, temp, deletion_count;
    CompanyNode* target_company;
    QuoteNode** quote_link;

    if (num_tokens != 4) erroetermina(0, m);
    if (!is_uint(token_array[2]) || !is_uint(token_array[3])) erroetermina(0, m);
    ticker_symbol = token_array[1];
    start_day = atoi(token_array[2]);
    end_day = atoi(token_array[3]);
    if (start_day > end_day) { temp = start_day; start_day = end_day; end_day = temp; }

    target_company = find_company(m, ticker_symbol);
    if (target_company == NULL) erroetermina(3, m);

    deletion_count = 0;
    quote_link = &target_company->quotes_head;
    while (*quote_link != NULL) {
        if ((*quote_link)->day >= start_day && (*quote_link)->day <= end_day) {
            QuoteNode* to_delete = *quote_link;
            *quote_link = to_delete->next;
            free(to_delete);
            target_company->quotes_count--;
            deletion_count++;
        } else {
            quote_link = &(*quote_link)->next;
        }
    }
    PRINT_REMOVED(deletion_count);
}

static void cmd_company_add(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    const char* company_name;
    const char* sector_name;
    CompanyNode* new_company;

    if (num_tokens != 4) erroetermina(0, m);
    ticker_symbol = token_array[1];
    company_name   = token_array[2];
    sector_name = token_array[3];
    if (find_company(m, ticker_symbol) != NULL) erroetermina(4, m);
    if (strlen(ticker_symbol) >= MAX_TICKER) erroetermina(0, m);
    if (strlen(company_name)   >= MAX_NAME)   erroetermina(0, m);
    if (strlen(sector_name) >= MAX_SECTOR) erroetermina(0, m);
    new_company = insert_company(m, ticker_symbol, company_name, sector_name);
    if (new_company == NULL) erroetermina(4, m);
    PRINT_OK();
}

static void cmd_company_edit(Market* m, int num_tokens, char* token_array[])
{
    const char* ticker_symbol;
    const char* company_name;
    const char* sector_name;
    CompanyNode* target_company;

    if (num_tokens != 4) erroetermina(0, m);
    ticker_symbol = token_array[1];
    company_name   = token_array[2];
    sector_name = token_array[3];
    if (strlen(company_name)   >= MAX_NAME)   erroetermina(0, m);
    if (strlen(sector_name) >= MAX_SECTOR) erroetermina(0, m);
    target_company = find_company(m, ticker_symbol);
    if (target_company == NULL) { erroetermina(5, m); return; }
    strcpy(target_company->name, company_name);
    strcpy(target_company->sector, sector_name);
    PRINT_OK();
}

static void cmd_company_remove(Market* m, int num_tokens, char* token_array[])
{
    CompanyNode* target_company;
    if (num_tokens != 2) erroetermina(0, m);
    target_company = find_company(m, token_array[1]);
    if (target_company == NULL) erroetermina(6, m);
    remove_company_ptr(m, target_company);
    PRINT_OK();
}

static void cmd_market_purge_bankrupt(Market* m, int num_tokens)
{
    CompanyNode* current_company;
    if (num_tokens != 1) erroetermina(0, m);
    printf("MARKET.PURGE.BANKRUPT\n");
    current_company = m->companies_head;
    while (current_company != NULL) {
        CompanyNode* next_company = current_company->next;
        if (is_bankrupt(current_company)) {
            PRINT_BANKRUPT(current_company->ticker);
            remove_company_ptr(m, current_company);
        }
        current_company = next_company;
    }
}

/* ============== INVEST.SUGGEST ============== */
static double last_close(const CompanyNode* company)
{
    QuoteNode* quote_ptr;
    if (company->quotes_head == NULL) return -1.0;
    quote_ptr = company->quotes_head;
    while (quote_ptr->next != NULL) quote_ptr = quote_ptr->next;
    return (double) quote_ptr->close;
}

static double total_volume(const CompanyNode* company)
{
    double volume_sum = 0.0;
    QuoteNode* quote_ptr;
    for (quote_ptr = company->quotes_head; quote_ptr != NULL; quote_ptr = quote_ptr->next) {
        volume_sum += (double) quote_ptr->volume;
    }
    return volume_sum;
}

static double mean_close(const CompanyNode* company)
{
    double close_sum = 0.0;
    QuoteNode* quote_ptr;
    if (company->quotes_count == 0) return 0.0;
    for (quote_ptr = company->quotes_head; quote_ptr != NULL; quote_ptr = quote_ptr->next) {
        close_sum += (double) quote_ptr->close;
    }
    return close_sum / company->quotes_count;
}

static int cmp_desc_metric(const void* a, const void* b)
{
    const Candidate* cand_a = (const Candidate*) a;
    const Candidate* cand_b = (const Candidate*) b;
    if (cand_a->metric < cand_b->metric) return 1;
    if (cand_a->metric > cand_b->metric) return -1;
    return strcmp(cand_a->company->ticker, cand_b->company->ticker);
}

static int cmp_asc_metric(const void* a, const void* b)
{
    const Candidate* cand_a = (const Candidate*) a;
    const Candidate* cand_b = (const Candidate*) b;
    if (cand_a->metric > cand_b->metric) return 1;
    if (cand_a->metric < cand_b->metric) return -1;
    return strcmp(cand_a->company->ticker, cand_b->company->ticker);
}

static void cmd_invest_suggest(Market* m, int num_tokens, char* token_array[])
{
    int cash_amount, strategy_id;
    int total_count, array_index, top_count, portion, i;
    Candidate* candidate_array;
    CompanyNode* current_company;

    if (num_tokens != 3) erroetermina(0, m);
    if (!is_uint(token_array[1])) erroetermina(0, m);
    if (!is_uint(token_array[2])) erroetermina(0, m);
    cash_amount = atoi(token_array[1]);
    strategy_id = atoi(token_array[2]);
    if (strategy_id < 1 || strategy_id > 3) erroetermina(0, m);

    total_count = 0;
    for (current_company = m->companies_head; current_company != NULL; current_company = current_company->next) {
        if (current_company->quotes_count > 0) total_count++;
    }

    if (total_count == 0) {
        PRINT_SUGGEST_HEADER(0);
        return;
    }

    candidate_array = (Candidate*) malloc(sizeof(Candidate) * total_count);
    if (candidate_array == NULL) { erroetermina(0, m); return; }

    array_index = 0;
    for (current_company = m->companies_head; current_company != NULL; current_company = current_company->next) {
        if (current_company->quotes_count == 0) continue;
        candidate_array[array_index].company = current_company;
        if (strategy_id == 1)      candidate_array[array_index].metric = total_volume(current_company);
        else if (strategy_id == 2) candidate_array[array_index].metric = mean_close(current_company);
        else                    candidate_array[array_index].metric = last_close(current_company);
        array_index++;
    }

    if (strategy_id == 3) {
        qsort(candidate_array, total_count, sizeof(Candidate), cmp_asc_metric);
    } else {
        qsort(candidate_array, total_count, sizeof(Candidate), cmp_desc_metric);
    }

    top_count = total_count < 5 ? total_count : 5;
    PRINT_SUGGEST_HEADER(top_count);

    portion = cash_amount / 5;
    for (i = 0; i < top_count; i++) {
        double last_price = last_close(candidate_array[i].company);
        int quantity = 0;
        if (last_price > 0.0) {
            quantity = (int) ((double) portion / last_price);
        }
        PRINT_SUGGESTION(candidate_array[i].company->ticker, quantity);
    }

    free(candidate_array);
}

// DISPATCH
static int dispatch_command(Market* m, char* input_line)
{
    char working_buffer[1024];
    char* token_array[16];
    int token_count;

    rstrip(input_line);
    if (input_line[0] == '\0') return 1;
    if (strcmp(input_line, "END") == 0) return 0;

    strcpy(working_buffer, input_line);
    token_count = tokenize_spaces(working_buffer, token_array, 16);
    if (token_count <= 0) erroetermina(0, m);

    if      (strcmp(token_array[0], "LOAD") == 0)                  cmd_load(m, token_count, token_array);
    else if (strcmp(token_array[0], "COMPANY.LIST") == 0)          cmd_company_list(m, token_count);
    else if (strcmp(token_array[0], "QUOTE.LIST") == 0)            cmd_quote_list(m, token_count, token_array);
    else if (strcmp(token_array[0], "QUOTE.ADD") == 0)             cmd_quote_add(m, token_count, token_array);
    else if (strcmp(token_array[0], "QUOTE.REMOVE") == 0)          cmd_quote_remove(m, token_count, token_array);
    else if (strcmp(token_array[0], "QUOTE.REMOVE.RANGE") == 0)    cmd_quote_remove_range(m, token_count, token_array);
    else if (strcmp(token_array[0], "COMPANY.ADD") == 0)           cmd_company_add(m, token_count, token_array);
    else if (strcmp(token_array[0], "COMPANY.EDIT") == 0)          cmd_company_edit(m, token_count, token_array);
    else if (strcmp(token_array[0], "COMPANY.REMOVE") == 0)        cmd_company_remove(m, token_count, token_array);
    else if (strcmp(token_array[0], "MARKET.PURGE.BANKRUPT") == 0) cmd_market_purge_bankrupt(m, token_count);
    else if (strcmp(token_array[0], "INVEST.SUGGEST") == 0)        cmd_invest_suggest(m, token_count, token_array);
    else                                                    erroetermina(0, m);

    return 1;
}

// MAIN
int main(void)
{
    Market market_data = { NULL, 0 };
    char input_buffer[1024];

    if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) erroetermina(0, &market_data);
    rstrip(input_buffer);

    if (strcmp(input_buffer, "MODE FUNC") == 0) {
        while (fgets(input_buffer, sizeof(input_buffer), stdin) != NULL) {
            if (!dispatch_command(&market_data, input_buffer)) break;
        }
    } else if (strcmp(input_buffer, "MODE Pandora") == 0) {
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) {
            PRINT_ERROR_PANDORA();
            free_market(&market_data);
            return 0;
        }
        rstrip(input_buffer);
        if (input_buffer[0] == '\0' || !load_csv(&market_data, input_buffer)) {
            PRINT_ERROR_PANDORA();
            free_market(&market_data);
            return 0;
        }
        PRINT_OK();
    } else {
        erroetermina(0, &market_data);
    }

    free_market(&market_data);
    return 0;
}