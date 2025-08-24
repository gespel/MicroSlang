//
// Created by Sten on 24.08.2025.
//

#ifndef MICROSLANG_H
#define MICROSLANG_H
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

typedef enum SlangLogLevel {
    DBG,
    INFO,
    WARN,
    ERR,
} SlangLogLevel;

void printDebugMessage(SlangLogLevel ll, char* message) {
    char buffer[30];
    struct timeval tv;
    time_t curtime;
    gettimeofday(&tv, NULL);
    curtime = tv.tv_sec;
    strftime(buffer,30,"%d-%m-%Y %T", localtime(&curtime));

    if (ll == ERR) {
        printf("[Slang] \033[34m%s\033[0m - \033[91mERROR\033[0m: %s\n", buffer, message);
        return;
    }
#ifdef SLANG_DEBUG
    char* prefix = malloc(sizeof(char)*16);
    switch (ll) {
        case DBG: prefix = "\033[95mDEBUG\033[0m"; break;
        case INFO: prefix = "\033[92mINFO\033[0m"; break;
        case WARN: prefix = "\033[93mWARNING\033[0m"; break;
            //case ERR: prefix = "\033[91mERROR\033[0m"; break;
    }

    printf("[Slang] \033[34m%s\033[0m - %s: %s\n", buffer, prefix, message);
#endif
}

#define LOGDEBUG(...) do { \
char* dbgmsg = malloc(8192); \
if (dbgmsg) { \
snprintf(dbgmsg, 8192, __VA_ARGS__); \
printDebugMessage(DBG, dbgmsg); \
free(dbgmsg); \
} \
} while (0)

#define LOGINFO(...) do { \
char* dbgmsg = malloc(8192); \
if (dbgmsg) { \
snprintf(dbgmsg, 8192, __VA_ARGS__); \
printDebugMessage(INFO, dbgmsg); \
free(dbgmsg); \
} \
} while (0)

#define LOGERROR(...) do { \
char* dbgmsg = malloc(8192); \
if (dbgmsg) { \
snprintf(dbgmsg, 8192, __VA_ARGS__); \
printDebugMessage(ERR, dbgmsg); \
free(dbgmsg); \
} \
} while (0)

typedef struct WavetableOscillator {
    float* frequency;
    float* sample;
    float frequencyMultiplier;
    float volume;
    int index;
    int wavetableLength;
    int sampleRate;
    char* name;
    float* waveTable;
    int isOutput;
} WavetableOscillator;

typedef struct SawtoothOscillator {
    float* frequency;
    float* sample;
    float frequencyMultiplier;
    float volume;
    float phase;
    int sampleRate;
    char* name;
    int isOutput;
} SawtoothOscillator;

typedef struct SquareOscillator {
    float* frequency;
    float* sample;
    float frequencyMultiplier;
    float volume;
    float phase;
    int sampleRate;
    char* name;
    int isOutput;
    int index;
} SquareOscillator;

typedef struct SineOscillator {
    float* frequency;
    float* sample;
    float frequencyMultiplier;
    float volume;
    float phase;
    int sampleRate;
    char* name;
    int isOutput;
} SineOscillator;

typedef enum OscillatorType {
    WAVETABLE, SQUARE, SAWTOOTH, SINE
} OscillatorType;

typedef union OscillatorData {
    WavetableOscillator* wavetable;
    SawtoothOscillator* sawtooth;
    SineOscillator* sine;
    SquareOscillator* square;
} OscillatorData;

typedef struct Oscillator {
    OscillatorType type;
    OscillatorData* data;
} Oscillator;

typedef enum TokenType {
    IDENTIFIER,
    NUMBER,
    FUNCTION,
    SEMICOLON,
    BRACKETLEFT,
    BRACKETRIGHT,
    PARANTHESISLEFT,
    PARANTHESISRIGHT,
    ASSIGN,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    RETURN,
    FOR,
    IF,
    COMMA,
    WHILE,
    SMALLER,
    GREATER,
    SINEOSC,
    TRUESINEOSC,
    SAWOSC,
    WAVEOSC,
    SQUAREOSC,
    INPUTA,
    INPUTB,
    INPUTC,
    INPUTD,
    NOTEMARKER,
} TokenType;

typedef struct Token {
    TokenType tt;
    char* value;
} Token;

typedef struct Variable {
    char* name;
    float value;
} Variable;

typedef struct Function {
    char* name;
    Token* function_tokens;
    size_t function_tokens_length;
    char** vars;
    size_t vars_length;
} Function;

typedef struct Rack {
    int* sampleRate;
    int* bufferSize;
    Oscillator** oscillators;
    int numOscillators;
} Rack;

typedef struct SlangInterpreter {
    int functions_length;
    Function* functions[8192];
    int vars_length;
    Variable* variables[8192];
    Token* tokens;
    int numTokens;
    int openBrackets;
    int last_token_index;
    Rack* main_rack;
    float *inputs[4];
} SlangInterpreter;


void tokenizeStrings(Token* out, int numTokens) {
    for(int x = 0; x < numTokens; x++) {
        if(out[x].tt == IDENTIFIER) {
            char* value = out[x].value;
            if(strcmp(value, "fn") == 0) {
                out[x].tt = FUNCTION;
            }
            else if(strcmp(value, "for") == 0) {
                out[x].tt = FOR;
            }
            else if(strcmp(value, "if") == 0) {
                out[x].tt = IF;
            }
            else if(strcmp(value, "return") == 0) {
                out[x].tt = RETURN;
            }
            else if(strcmp(value, "while") == 0) {
                out[x].tt = WHILE;
            }
            else if(strcmp(value, "sineosc") == 0) {
                out[x].tt = SINEOSC;
            }
            else if(strcmp(value, "sawtoothosc") == 0) {
                out[x].tt = SAWOSC;
            }
            else if(strcmp(value, "wavetableosc") == 0) {
                out[x].tt = WAVEOSC;
            }
            else if(strcmp(value, "truesineosc") == 0) {
                out[x].tt = TRUESINEOSC;
            }
            else if (strcmp(value, "squareosc") == 0) {
                out[x].tt = SQUAREOSC;
            }
            else if(strcmp(value, "inputa") == 0) {
                out[x].tt = INPUTA;
            }
            else if(strcmp(value, "inputb") == 0) {
                out[x].tt = INPUTB;
            }
            else if(strcmp(value, "inputc") == 0) {
                out[x].tt = INPUTC;
            }
            else if(strcmp(value, "inputd") == 0) {
                out[x].tt = INPUTD;
            }
        }
    }
}

Token* tokenize(char* input, int* length) {
    char *cleaned = calloc(strlen(input), sizeof(char));
    int cleanedLength = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == '/' && input[i+1] == '/') {
            while (input[i] != '\n' && i < strlen(input)) {
                i++;
            }
        }
        else {
            cleaned[cleanedLength] = input[i];
            cleanedLength++;
        }
    }

	Token* out = malloc(1024*sizeof(Token));
	char* tokenString;
  	int tokenCount = 0;
  	tokenString = strtok(cleaned, " \n\t\r");
  	while(tokenString != NULL) {
        for(size_t j = 0; j < strlen(tokenString); j++) {
            Token temp;
            char *tmpString = malloc(sizeof(char) * 2);

            //printf("lexing char: %c\n", tokenString[j]);
            if(isalpha((unsigned char)tokenString[j])) {
                char* ns = calloc(128, sizeof(char));
                int nsc = 0;
                while(isalpha((unsigned char)tokenString[j]) || isdigit((unsigned char)tokenString[j]) || tokenString[j] == '#') {
                    ns[nsc] = tokenString[j];
                    j++;
                    nsc++;
                }
                j--;

                temp.tt = IDENTIFIER;
                temp.value = ns;
            }
            else if(tokenString[j] == ';') {
                temp.tt = SEMICOLON;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '=') {
                temp.tt = ASSIGN;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '(') {
                //printf("Opening PARANTHESISLEFT found!\n");
                temp.tt = PARANTHESISLEFT;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == ')') {
                temp.tt = PARANTHESISRIGHT;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '{') {
                temp.tt = BRACKETLEFT;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '}') {
                temp.tt = BRACKETRIGHT;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '+') {
                temp.tt = PLUS;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '-') {
                temp.tt = MINUS;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '*') {
                temp.tt = MULTIPLY;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '/') {
                temp.tt = DIVIDE;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;

            }
            else if(tokenString[j] == '>') {
                temp.tt = GREATER;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == '<') {
                temp.tt = SMALLER;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(tokenString[j] == ',') {
                temp.tt = COMMA;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if (tokenString[j] == '$') {
                temp.tt = NOTEMARKER;
                tmpString[0] = tokenString[j];
                tmpString[1] = '\0';
                temp.value = tmpString;
            }
            else if(isdigit((unsigned char)tokenString[j])) {
                //printf("DIGIT found! %c\n", tokenString[j]);
                char* ns = calloc(128, sizeof(char));
                int nsc = 0;
                while(isdigit((unsigned char)tokenString[j])) {
                    //printf("%c is a digit\n", tokenString[j]);
                    ns[nsc] = tokenString[j];
                    j++;
                    nsc++;
                }
                j--;

                temp.tt = NUMBER;
                temp.value = ns;
                //printf("Parsed number: %s\n", ns);
            }
            out[tokenCount] = temp;
            tokenCount++;
        }
        tokenString = strtok(NULL, " \n\t\r");
    }

    tokenizeStrings(out, tokenCount);

    *length = tokenCount;

    return out;
}


char* tokenTypeToString(TokenType input) {
    char* out;
    switch (input) {
    case IDENTIFIER:
        out = "Identifier";
        break;
    case NUMBER:
        out = "Number";
        break;
    case FUNCTION:
        out = "Function";
        break;
    case SEMICOLON:
        out = "Semicolon";
        break;
    case BRACKETLEFT:
        out = "Bracketsleft";
        break;
    case BRACKETRIGHT:
        out = "Bracketright";
        break;
    case PARANTHESISLEFT:
        out = "Paranthesisleft";
        break;
    case PARANTHESISRIGHT:
        out = "Paranthesisright";
        break;
    case ASSIGN:
        out = "Assign";
        break;
    case PLUS:
        out = "Plus";
        break;
    case MINUS:
        out = "Minus";
        break;
    case MULTIPLY:
        out = "Multiply";
        break;
    case DIVIDE:
        out = "Divide";
        break;
    case FOR:
        out = "For";
        break;
    case IF:
        out = "If";
        break;
    case COMMA:
        out = "Comma";
        break;
    case WHILE:
        out = "While";
        break;
    case SAWOSC:
        out = "SawtoothOscillator";
        break;
    case SINEOSC:
        out = "SineOscillator";
        break;
    case WAVEOSC:
        out = "WaveOscillator";
        break;
	case TRUESINEOSC:
		out = "TruesineOscillator";
		break;
    case SQUAREOSC:
        out = "SquareOscillator";
        break;
    case INPUTA:
        out = "InputA";
        break;
    case INPUTB:
        out = "InputB";
        break;
    case INPUTC:
        out = "InputC";
        break;
    case INPUTD:
        out = "InputD";
        break;
    case NOTEMARKER:
        out = "Notemarker";
        break;
    default:
        out = "Unknown";
        break;
    }

    return out;
}

void increase(int* i) {
    (*i)++;
}

float interpret(SlangInterpreter* si);

void copyInterpreter(SlangInterpreter* src, SlangInterpreter* dst) {
    memcpy(dst, src, sizeof(SlangInterpreter));
    dst->tokens = malloc(sizeof(Token) * src->numTokens);
    memcpy(dst->tokens, src->tokens, sizeof(Token) * src->numTokens);

    for (int i = 0; i < src->functions_length; i++) {
        dst->functions[i] = malloc(sizeof(Function));
        memcpy(dst->functions[i], src->functions[i], sizeof(Function));
    }

    for (int i = 0; i < src->vars_length; i++) {
        dst->variables[i] = malloc(sizeof(Variable));
        memcpy(dst->variables[i], src->variables[i], sizeof(Variable));
    }
    dst->functions_length = src->functions_length;
    dst->vars_length = src->vars_length;
    dst->numTokens = src->numTokens;
    dst->openBrackets = src->openBrackets;
    dst->last_token_index = src->last_token_index;
    dst->main_rack = src->main_rack;
}

int consume(int* i, Token token, TokenType expected) {
#ifdef SLANG_DEBUG
    LOGDEBUG("Consuming %s now. (Expecting %s): %s", tokenTypeToString(token.tt), tokenTypeToString(expected), token.value);
#endif
    if(token.tt == expected) {
        (*i)++;
        return 1;
    }
    else {
        LOGERROR("WRONG TOKEN! EXPECTED \"%s\" GOT \"%s\" INSTEAD (Value: %s)\n", tokenTypeToString(expected), tokenTypeToString(token.tt), token.value);
        exit(-1);
        return 0;
    }
}

void linkInput(SlangInterpreter* si, int nr, float *value) {
    si->inputs[nr] = value;
}

int peek(Token token, TokenType expected) {
    if(token.tt == expected) {
        return 1;
    }
    else {
        LOGERROR("WRONG TOKEN! EXPECTED \"%s\" GOT \"%s\" INSTEAD\n", tokenTypeToString(expected), tokenTypeToString(token.tt));
        exit(-1);
        return 0;
    }
}

void addFunction(SlangInterpreter* si, Function* input) {
    si->functions[si->functions_length] = input;
    si->functions_length++;
}

void addVariable(SlangInterpreter* input_inter, Variable* input) {
    input_inter->variables[input_inter->vars_length] = input;
    input_inter->vars_length++;
}

void removeVariable(SlangInterpreter* si, char* name) {
    //TODO!
}

Variable* getVariableByName(SlangInterpreter* si, char* name) {
    for(size_t variableIndex = 0; variableIndex < si->vars_length; variableIndex++) {
        if(si->variables[variableIndex] == NULL) {
            printDebugMessage(ERR, "OUT OF BOUNDS FOR VARIABLE FETCH");
            exit(1);
        }
        if(strcmp(si->variables[variableIndex]->name, name) == 0) {
            return si->variables[variableIndex];
        }
    }
    return NULL;
}

void printTokens(Token* tokens, int length) {
    for(int j = 0; j < length; j++) {
        printf("%s with value %s\n", tokenTypeToString(tokens[j].tt), tokens[j].value);
    }
}

void printAudioBuffer(float* audioBuffer, int length) {
    for(int j = 0; j < length; j++) {
        if (audioBuffer[j]) {
            printf("%lf\n", audioBuffer[j]);
            //printf("\t%d: %lf ", j, audioBuffer[j]);
            //if ((j+1) % 8 == 0) {
            //    printf("\n");
            ///}
        }

    }
}


Token getToken(SlangInterpreter* si, int i) {
    return si->tokens[i];
}

void tokenError(TokenType expected, TokenType got) {
    printf("Unexpected token! Expected '%s' but got '%s'\n", tokenTypeToString(expected), tokenTypeToString(got));
    exit(1);
}

void generalError(char* msg) {
    printf("[ERROR] %s", msg);
    exit(1);
}

void printAllVariables(SlangInterpreter* si) {
#ifdef SLANG_DEBUG
    LOGINFO("=======================================================");
    LOGINFO("Variables:");
    for(size_t i = 0; i < si->vars_length; i++) {
        LOGINFO("%s: %lf", si->variables[i]->name, si->variables[i]->value);
    }
    LOGINFO("=======================================================");
#endif
}

void printAllOscillators(SlangInterpreter* si) {
#ifdef SLANG_DEBUG
    LOGINFO("=======================================================");
    LOGINFO("Oscillators:");
    for(int i = 0; i < si->main_rack->numOscillators; i++) {
        switch (si->main_rack->oscillators[i]->type) {
            case SINE:
                LOGINFO("SineOscillator %s: %lf Hz and %lf volume-multiplier", si->main_rack->oscillators[i]->data->sine->name, si->main_rack->oscillators[i]->data->sine->frequency[0], si->main_rack->oscillators[i]->data->sine->volume);
                break;
            case WAVETABLE:
                LOGINFO("WavetableOscillator %s: %lf Hz and %lf volume-multiplier", si->main_rack->oscillators[i]->data->wavetable->name, si->main_rack->oscillators[i]->data->wavetable->frequency[0], si->main_rack->oscillators[i]->data->wavetable->volume);
                break;
            case SAWTOOTH:
                LOGINFO("SawtoothOscillator %s: %lf Hz and %lf volume-multiplier", si->main_rack->oscillators[i]->data->sawtooth->name, si->main_rack->oscillators[i]->data->sawtooth->frequency[0], si->main_rack->oscillators[i]->data->sawtooth->volume);
                break;
            case SQUARE:
                LOGINFO("SquareOscillator %s: %lf Hz and %lf volume-multiplier", si->main_rack->oscillators[i]->data->square->name, si->main_rack->oscillators[i]->data->square->frequency[0], si->main_rack->oscillators[i]->data->square->volume);
                break;
        }

    }
    LOGINFO("=======================================================");
#endif
}

void printAllFunctions(SlangInterpreter* si) {
#ifdef SLANG_DEBUG
    LOGINFO("=======================================================");
    LOGINFO("Functions:");
    for(size_t i = 0; i < si->functions_length; i++) {
        LOGINFO("functionname: %s", si->functions[i]->name);
        for(size_t j = 0; j < si->functions[i]->function_tokens_length; j++) {
            LOGDEBUG("%s -> %s", tokenTypeToString(si->functions[i]->function_tokens[j].tt), si->functions[i]->function_tokens[j].value);
        }
    }
    LOGINFO("=======================================================");
#endif
}

float noteNameToFrequency(char *name) {
    char *notes[] = {"c", "c#", "d", "d#", "e", "f", "f#", "g", "g#", "a", "a#", "b"};
    float c0 = 16.3516;
    int noteIndex = 0;
    char *noteName = malloc(sizeof(char) * 3);


    if (name[1] == '#') {
        noteName[0] = name[0];
        noteName[1] = name[1];
        noteName[2] = '\0';
        noteIndex = name[2] - '0';
    }
    else {
        noteName[0] = name[0];
        noteName[1] = '\0';
        noteIndex = name[1] - '0';
    }

    int index = 0;
    for (int i = 0; i < 12; i++) {
        if (strcmp(noteName, notes[i]) == 0) {
            index = i;
        }
    }

    float baseFrequency = c0 * pow(2, (float)index/12);

    float frequency = baseFrequency * pow(2, noteIndex);
	free(noteName);
    return frequency;
}

void inc(int* i) {
    (*i)++;
}

void dec(int* i) {
    (*i)--;
}

SlangInterpreter* createSlangInterpreter(Token* tokens, size_t numTokens) {
    SlangInterpreter* out = malloc(sizeof(SlangInterpreter));
    out->tokens = tokens;
    out->numTokens = numTokens;
    out->openBrackets = 0;
    out->last_token_index = 0;
    out->main_rack = malloc(sizeof(Rack));
    out->main_rack->oscillators = malloc(sizeof(Oscillator) * 128);
    out->main_rack->numOscillators = 0;
    out->functions_length = 0;
    out->vars_length = 0;
    return out;
}

void addTokensToInterpreter(SlangInterpreter* si, Token* tokens, size_t numTokens) {
    for(int i = 0; i < numTokens; i++) {
        si->tokens[si->numTokens + i] = tokens[i];
    }
    si->numTokens += numTokens;
}

Function* getFunctionByName(SlangInterpreter* si, char* name) {
    for(size_t i = 0; i < si->functions_length; i++) {
        if(strcmp(si->functions[i]->name, name) == 0) {
            return si->functions[i];
        }
    }
#ifdef SLANG_DEBUG
    LOGDEBUG("Function %s was not found!", name);
#endif
    return NULL;
}

float terminal(SlangInterpreter* si, int* i) {
    //printDebugMessage(DBG, "Calling terminal:");
    //printDebugMessage(DBG, tokenTypeToString(si->tokens[*i].tt));
    float out;
    switch(si->tokens[*i].tt) {
        case NUMBER:
            out = atof(si->tokens[*i].value);
            inc(i);
            break;
        case IDENTIFIER:
            if(getFunctionByName(si, si->tokens[*i].value)) {
                Function* f = getFunctionByName(si, si->tokens[*i].value);
                if(f == NULL) {
                    LOGERROR("Function not found!");
                    exit(-1);
                }

                consume(i, si->tokens[*i], IDENTIFIER);
                consume(i, si->tokens[*i], PARANTHESISLEFT);

                float* arguments = malloc(sizeof(float) * 512);
                int arg_counter = 0;

                while(si->tokens[*i].tt != PARANTHESISRIGHT) {

                    arguments[arg_counter] = terminal(si, i);
                    #ifdef SLANG_DEBUG
                    LOGDEBUG("argument: %lf", arguments[arg_counter]);
                    #endif
                    arg_counter++;
                    if(si->tokens[*i].tt != PARANTHESISRIGHT) {
                        consume(i, si->tokens[*i], COMMA);
                    }
                }

                if(arg_counter != f->vars_length) {
                    printDebugMessage(ERR, "Number of function call is not equal to function definition!");
                    exit(-1);
                }

                consume(i, si->tokens[*i], PARANTHESISRIGHT);

                /*SlangInterpreter* function_interpreter = malloc(sizeof(SlangInterpreter));

                function_interpreter->tokens = f->function_tokens;
                function_interpreter->numTokens = f->function_tokens_length;*/

				SlangInterpreter *function_interpreter = createSlangInterpreter(f->function_tokens, f->function_tokens_length);

                for(size_t vi = 0; vi < f->vars_length; vi++) {
                    Variable* nv = malloc(sizeof(Variable));
                    nv->name = f->vars[vi];
                    nv->value = arguments[vi];
                    printDebugMessage(INFO, "Adding variable:");
                    printDebugMessage(INFO, nv->name);
                    addVariable(function_interpreter, nv);
                }

                for(size_t function_index = 0; function_index < si->functions_length; function_index++) {
                    function_interpreter->functions[function_index] = si->functions[function_index];
                }
                function_interpreter->functions_length = si->functions_length;
                printAllFunctions(function_interpreter);
                printAllVariables(function_interpreter);
                //exit(-1);
                out = interpret(function_interpreter);
                free(function_interpreter);
                //printAllVariables(function_interpreter);
                //printAllFunctions(function_interpreter);
            }
			//else if () {

			//}
            else {
                Variable* tvar = getVariableByName(si, si->tokens[*i].value);
                if(tvar == NULL) {
                    LOGERROR("%s Variable is unkown!", si->tokens[*i].value);
                    exit(-1);
                }
                out = tvar->value;
                inc(i);
            }
            break;
        case NOTEMARKER:
            consume(i, si->tokens[*i], NOTEMARKER);
            out = noteNameToFrequency(si->tokens[*i].value);
            consume(i, si->tokens[*i], IDENTIFIER);
            break;
        case INPUTA:
            out = si->inputs[0][0];
            break;
        case INPUTB:
            out = si->inputs[1][0];
            break;
        case INPUTC:
            out = si->inputs[2][0];
            break;
        case INPUTD:
            out = si->inputs[3][0];
            break;
        default:
            generalError("Terminal expected NUMBER or IDENTIFIER");
            exit(-1);
    }
    LOGDEBUG("Terminal: %lf", out);
    return out;
}

float l3_expression(SlangInterpreter* si, int* i);

float l1_expression(SlangInterpreter* si, int* i) {
    printDebugMessage(DBG, "Called expression");
    //printDebugMessage(tokenTypeToString(s->tokens[*i].tt));
    //printDebugMessage(s->tokens[*i].value);
    float left, right;
    if(si->tokens[*i].tt == PARANTHESISLEFT) {
        //printDebugMessage("Hit parantheses!");
        consume(i, si->tokens[*i], PARANTHESISLEFT);
        left = l3_expression(si, i);
        consume(i, si->tokens[*i], PARANTHESISRIGHT);
    }
    else {
        //printDebugMessage("No parantheses. Regular left...");
        left = terminal(si, i);
    }
    LOGDEBUG("l1 Returning left: %lf", left);
    return left;
}

float l2_expression(SlangInterpreter* si, int* i) {
    float left = l1_expression(si, i);
    while (1) {
        switch(getToken(si, *i).tt) {
            case MULTIPLY:
                consume(i, si->tokens[*i], MULTIPLY);
                left *= l1_expression(si, i);  // <-- korrekt!
                break;
            case DIVIDE:
                consume(i, si->tokens[*i], DIVIDE);
                left /= l1_expression(si, i);  // <-- korrekt!
                break;
            default:
                LOGDEBUG("l2 Returning left: %lf", left);
                return left;
        }
    }
}

float l3_expression(SlangInterpreter* si, int* i) {
    float left = l2_expression(si, i);
    while (1) {
        switch(getToken(si, *i).tt) {
            case PLUS:
                consume(i, si->tokens[*i], PLUS);
                left += l2_expression(si, i);  // <-- korrekt!
                break;
            case MINUS:
                consume(i, si->tokens[*i], MINUS);
                left -= l2_expression(si, i);  // <-- korrekt!
                break;
            default:
                LOGDEBUG("l3 Returning left: %lf", left);
                return left;
        }
    }
}

char* getInterpreterStatusString(SlangInterpreter* si) {
    char* out = calloc(8192, sizeof(char));

    for (int i = 0; i < si->numTokens; i++) {
        char* tbuf = malloc(32 * sizeof(char));
        snprintf(tbuf, 32, "%s -> %s\n", tokenTypeToString(si->tokens[i].tt), si->tokens[i].value);
        strcat(out, tbuf);
    }

    return out;
}

float interpret(SlangInterpreter* si) {
    printDebugMessage(INFO, "Interpreter started!");
    //printAllVariables(si);
    float out = 0.0;
    int numTokens = si->numTokens;
    Token* tokens = si->tokens;

    int i;
    for(i = si->last_token_index; i < numTokens; i++) {
        if(tokens[i].tt == IDENTIFIER) {
            parseExpression(si, &i);
        }
        else if (tokens[i].tt == NUMBER) {
            parseExpression(si, &i);
        }
        else if(tokens[i].tt == FUNCTION) {
            parseFunction(si, &i);
        }
        else if(getToken(si, i).tt == RETURN) {
            consume(&i, tokens[i], RETURN);
            float out1 = l3_expression(si, &i);
            #ifdef SLANG_DEBUG
            LOGDEBUG("Returning now! Value: %lf", out1);
            #endif
            return out1;
        }
        else if(getToken(si, i).tt == SEMICOLON) {
            consume(&i, tokens[i], SEMICOLON);
            printDebugMessage(DBG, "Empty line.");
        }
        else if(getToken(si, i).tt == IF) {
            consume(&i, tokens[i], IF);
            consume(&i, tokens[i], PARANTHESISLEFT);

            printDebugMessage(DBG, "IF call found! Evaluating now!");

        	int l = checkLogic(si, &i);

            consume(&i, tokens[i], PARANTHESISRIGHT);
            consume(&i, tokens[i], BRACKETLEFT);
            int nrbr = si->openBrackets;
            si->openBrackets++;
            if (l == 0) {
                while (si->openBrackets > nrbr) {
                    if (getToken(si, i).tt == BRACKETRIGHT) {
                        si->openBrackets--;
                    }
                    i++;
                }
            }
        }
        else if(getToken(si, i).tt == WHILE) {
            consume(&i, tokens[i], WHILE);
			consume(&i, tokens[i], PARANTHESISLEFT);
			int logic_start_index = i;

			int open_parantheses = 1;
			while(open_parantheses > 0) {
				if (getToken(si, i).tt == PARANTHESISLEFT) {
					open_parantheses++;
				}
				if (getToken(si, i).tt == PARANTHESISRIGHT) {
					open_parantheses--;
				}
				i++;
			}
			consume(&i, tokens[i], BRACKETLEFT);

			int loop_body_index = i;
			int open_brackets = 1;
            int loop_body_tokens_length = 0;
            Token *loop_body_tokens = malloc(sizeof(Token) * 1024);
			while(open_brackets > 0) {
				if (getToken(si, i).tt == BRACKETLEFT) {
					open_brackets++;
				}
				if (getToken(si, i).tt == BRACKETRIGHT) {
					open_brackets--;
				}
                loop_body_tokens[loop_body_tokens_length] = tokens[i];
				i++;
			    loop_body_tokens_length++;
			}

            Function* loop_body = malloc(sizeof(Function));
        }
        else if(getToken(si, i).tt == BRACKETRIGHT) {
            if((si->openBrackets) > 0) {
                (si->openBrackets)--;
                consume(&i, tokens[i], BRACKETRIGHT);
            }
            else {
                printf("[ERROR] CLOSING BRACKET IS UNEXPECTED! Current openBrackets = %d\n", si->openBrackets);
                exit(-1);
            }
        }
        else if (isOscillator(getToken(si, i))) {
            parseOscillators(si, &i, NULL);
        }
        else {
            LOGERROR("Wrong token exception! Type: %s Value: %s", tokenTypeToString(si->tokens[i].tt), si->tokens[i].value);
        }
        i--;
    }
    si->last_token_index = i;
    LOGDEBUG("Last Token Index: %d", si->last_token_index);
    return 0;
}

int isOscillator(Token token) {
    if (token.tt == SEMICOLON || token.tt == SAWOSC || token.tt == TRUESINEOSC || token.tt == WAVEOSC || token.tt == SINEOSC || token.tt == SQUAREOSC) {
        return 1;
    }
    return 0;
}

int isInput(Token token) {
    if (token.tt == INPUTA || token.tt == INPUTB || token.tt == INPUTC || token.tt == INPUTD) {
        return 1;
    }
    return 0;
}

int getInputIndex(Token token) {
    if (token.tt == INPUTA) {
        return 0;
    }
    if (token.tt == INPUTB) {
        return 1;
    }
    if (token.tt == INPUTC) {
        return 2;
    }
    if (token.tt == INPUTD) {
        return 3;
    }
    return -1;
}

void setInput(SlangInterpreter* si, int index, float *value) {
    si->inputs[index] = value;
}



int checkLogic(SlangInterpreter* si, int* i) {
    float left = l3_expression(si, i);

    int operand = 0;

    if (getToken(si, *i).tt == ASSIGN) {
        operand = 1;
        consume(i, si->tokens[*i], ASSIGN);
    }
    else if (getToken(si, *i).tt == SMALLER) {
        operand = 2;
        consume(i, si->tokens[*i], SMALLER);
    }
    else if (getToken(si, *i).tt == GREATER) {
        operand = 3;
        consume(i, si->tokens[*i], GREATER);
    }
    else {
        LOGERROR("MALFORMED LOGIC STATEMENT.");
        exit(-1);
    }

    float right = l3_expression(si, i);

    switch (operand) {
        case 1:
            if (left == right) {
                return 1;
            }
            else {
                return 0;
            }
            break;
        case 2:
            if (left < right) {
                return 1;
            }
            else {
                return 0;
            }
            break;
        case 3:
            if (left > right) {
                return 1;
            }
            else {
                return 0;
            }
            break;
    }
}






#endif //MICROSLANG_H
