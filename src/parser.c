#include "parser.h"
#include <string.h>
#include <ctype.h>

/* Helper: skip leading whitespace */
static const char *skip_whitespace(const char *s) {
    while (*s && isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

/* Helper: skip trailing whitespace */
static int trim_end(char *s) {
    int len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    return len;
}

ParsedLine parse_line(const char *line) {
    ParsedLine result = {{0}, {0}, {0}, 0};

    if (!line) {
        return result;
    }

    /* Make a working copy */
    char buffer[512];
    strncpy(buffer, line, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    /* Strip comments (anything after #) */
    char *comment = strchr(buffer, '#');
    if (comment) {
        *comment = '\0';
    }

    /* Skip leading whitespace */
    char *ptr = (char *)skip_whitespace(buffer);

    if (*ptr == '\0') {
        return result; /* Empty line */
    }

    /* Check for label (word followed by ':') */
    char *colon = strchr(ptr, ':');
    if (colon) {
        /* Extract label */
        int label_len = colon - ptr;
        if (label_len > 0 && label_len < MAX_LABEL_LEN) {
            strncpy(result.label, ptr, label_len);
            result.label[label_len] = '\0';
            trim_end(result.label);
            /* Skip past ':' */
            ptr = (char *)skip_whitespace(colon + 1);
        }
    }

    if (*ptr == '\0') {
        result.valid = 1; /* Label only, valid */
        return result;
    }

    /* Extract mnemonic (first word) */
    const char *mnemonic_end = ptr;
    while (*mnemonic_end && !isspace((unsigned char)*mnemonic_end)) {
        mnemonic_end++;
    }

    int mnemonic_len = mnemonic_end - ptr;
    if (mnemonic_len > 0 && mnemonic_len < MAX_MNEMONIC_LEN) {
        strncpy(result.mnemonic, ptr, mnemonic_len);
        result.mnemonic[mnemonic_len] = '\0';
    } else {
        return result; /* No valid mnemonic */
    }

    /* Extract operands (everything after mnemonic) */
    ptr = (char *)skip_whitespace(mnemonic_end);
    if (*ptr) {
        strncpy(result.operands, ptr, MAX_OPERANDS_LEN - 1);
        result.operands[MAX_OPERANDS_LEN - 1] = '\0';
        trim_end(result.operands);
    }

    result.valid = 1;
    return result;
}
