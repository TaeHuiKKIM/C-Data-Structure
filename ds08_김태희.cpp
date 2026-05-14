#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 100
#define MAX_EXPR_SIZE 100

// 연산자 및 토큰의 종류를 정의하는 열거형
// lparen: (, rparen: ), plus: +, minus: -, times: *, divide: /, mod: %, eos: 끝, operand: 피연산자(숫자)
typedef enum { lparen, rparen, plus, minus, times, divide, mod, eos, operand } precedence;

char expr[MAX_EXPR_SIZE];        // 입력받은 중위 표기식 저장
int stack[MAX_STACK_SIZE];       // 연산자 및 계산값 저장을 위한 스택
int top = -1;                    // 스택의 최상단 포인터

/* 우선순위 테이블
   isp (in-stack precedence): 스택 안에서의 우선순위
   icp (incoming precedence): 스택에 들어올 때의 우선순위
   ( 가 icp는 높지만(20) 들어온 후 isp는 낮아지는(0) 이유는 다음에 오는 모든 연산자가 그 위에 쌓이게 하기 위함 */
static int isp[] = { 0, 19, 12, 12, 13, 13, 13, 0 };
static int icp[] = { 20, 19, 12, 12, 13, 13, 13, 0 };

// 스택에 데이터를 넣는 함수
void push(int item) {
	if (top >= MAX_STACK_SIZE - 1) return;
	stack[++top] = item;
}

// 스택에서 데이터를 꺼내는 함수
int pop() {
	if (top == -1) return -1;
	return stack[top--];
}

// 문자열에서 한 글자씩 읽어와 해당하는 토큰 종류를 반환하는 함수
precedence get_token(char* symbol, int* n) {
	*symbol = expr[(*n)++]; // 문자 하나를 읽고 인덱스 n 증가
	switch (*symbol) {
	case '(': return lparen;
	case ')': return rparen;
	case '+': return plus;
	case '-': return minus;
	case '/': return divide;
	case '*': return times;
	case '%': return mod;
	case '\0': return eos;
	default: return operand; // 위 케이스가 아니면 숫자로 간주
	}
}

// 연산자 토큰을 문자로 출력하는 보조 함수
void print_token(precedence token) {
	switch (token) {
	case plus: printf("+"); break;
	case minus: printf("-"); break;
	case times: printf("*"); break;
	case divide: printf("/"); break;
	case mod: printf("%%"); break;
	default: break;
	}
}

char postfix_expr[MAX_EXPR_SIZE]; // 변환된 후위 표기식을 저장할 배열
int p_idx = 0;                    // postfix_expr의 인덱스

// 1단계: 중위 표기식 -> 후위 표기식 변환 함수
void postfix(void) {
	char symbol;
	precedence token;
	int n = 0;
	top = 0;
	stack[0] = (int)eos; // 스택 바닥에 끝을 알리는 eos 삽입
	p_idx = 0;

	for (token = get_token(&symbol, &n); token != eos; token = get_token(&symbol, &n)) {
		if (token == operand) {
			// 1. 피연산자(숫자)는 즉시 출력 및 저장
			printf("%c", symbol);
			postfix_expr[p_idx++] = symbol;
		}
		else if (token == rparen) {
			// 2. 오른쪽 괄호 ')'가 나오면 왼쪽 괄호 '('가 나올 때까지 스택을 pop
			while (stack[top] != (int)lparen) {
				precedence popped = (precedence)pop();
				print_token(popped);
				postfix_expr[p_idx++] = "+-*/%"[popped - 2]; // 열거형 순서에 맞춰 문자 저장
			}
			pop(); // 스택에 남아있는 '(' 제거
		}
		else {
			// 3. 연산자일 경우: 스택 내 우선순위(isp)가 현재 연산자 우선순위(icp)보다 크거나 같으면 pop
			while (isp[stack[top]] >= icp[token]) {
				precedence popped = (precedence)pop();
				print_token(popped);
				postfix_expr[p_idx++] = "+-*/%"[popped - 2];
			}
			push((int)token); // 현재 연산자를 스택에 push
		}
	}
	// 스택에 남은 모든 연산자를 비움
	while ((token = (precedence)pop()) != eos) {
		print_token(token);
		postfix_expr[p_idx++] = "+-*/%"[token - 2];
	}
	postfix_expr[p_idx] = '\0'; // 문자열 끝 처리
	printf("\n");
}

// 2단계: 후위 표기식을 계산하는 함수
int eval(void) {
	precedence token;
	char symbol;
	int op1, op2;
	int n = 0;
	top = -1; // 스택 초기화

	// 변환된 후위 표기식을 expr 배열에 복사하여 재사용
	strncpy_s(expr, postfix_expr, 100);

	token = get_token(&symbol, &n);
	while (token != eos) {
		if (token == operand) {
			// 숫자를 만나면 정수로 변환('0'의 아스키 값을 뺌)하여 스택에 push
			push(symbol - '0');
		}
		else {
			// 연산자를 만나면 스택에서 숫자 두 개를 꺼내 연산 후 다시 push
			op2 = pop(); // 두 번째 피연산자
			op1 = pop(); // 첫 번째 피연산자
			switch (token) {
			case plus: push(op1 + op2); break;
			case minus: push(op1 - op2); break;
			case times: push(op1 * op2); break;
			case divide: push(op1 / op2); break;
			case mod: push(op1 % op2); break;
			default: break;
			}
		}
		token = get_token(&symbol, &n);
	}
	return pop(); // 최종 계산 결과 반환
}

int main() {
	FILE* fp;
	// "in.txt" 파일로부터 수식을 읽어옴
	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;
	if (fscanf_s(fp, "%s", expr, 100) == EOF) {
		fclose(fp);
		return 1;
	}
	fclose(fp);

	printf("컴퓨터학부 2024017691 김태희\n");

	postfix();       // 1. 후위 표기식으로 변환 및 출력
	printf("%d\n", eval()); // 2. 후위 표기식 계산 결과 출력

	return 0;
}