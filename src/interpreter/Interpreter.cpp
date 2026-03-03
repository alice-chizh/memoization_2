#include "Interpreter.h"
#include "../parser/AST.h"
#include <iostream>
#include <functional>

Interpreter::Interpreter(GlobalContext& globalContext,
                         FileLogger& logger,
                         IncrementalMemoizationSystem* incrementalMemoizer,
                         STMMemoizationSystem* stmMemoizer)
        : globalContext(globalContext),
          logger(logger),
          incrementalMemoizer(incrementalMemoizer),
          stmMemoizer(stmMemoizer),
          currentTransactionId(0),
          callDepth(0) {
    // Инициализация контекста выполнения
    executionContext.enterScope();
}

Value Interpreter::interpret(Program* program) {
    logger.log(LogLevel::INFO, "Начало интерпретации программы");

    // Посещаем корневой узел программы
    program->accept(*this);

    logger.log(LogLevel::INFO, "Завершение интерпретации программы");

    // Возвращаем значение по умолчанию
    return Value();
}

// Методы для посетителя AST
void Interpreter::visit(Program& program) {
    logger.log(LogLevel::DEBUG, "Посещение узла Program");

    // Обрабатываем глобальные переменные
    for (const auto& varDecl : program.globalVariables) {
        varDecl->accept(*this);
    }

    // Регистрируем функции в глобальном контексте
    for (const auto& funcDecl : program.functions) {
        globalContext.addFunction(funcDecl->name, funcDecl.get());
    }

    // Выполняем функцию main, если она существует
    if (globalContext.hasFunction("main")) {
        std::vector<Value> args;
        callFunction("main", args);
    }
}

void Interpreter::visit(VariableDeclaration& varDecl) {
    logger.log(LogLevel::DEBUG, "Посещение узла VariableDeclaration: " + varDecl.name);

    Value value;

    // Если есть инициализатор, вычисляем его значение
    if (varDecl.initializer) {
        value = evaluateExpression(varDecl.initializer.get());
    } else {
        // Инициализируем значение по умолчанию в зависимости от типа
        switch (varDecl.type) {
            case DataType::INT:
                value = Value(0);
                break;
            case DataType::CHAR:
                value = Value('\0');
                break;
            case DataType::FLOAT:
                value = Value(0.0f);
                break;
            case DataType::VOID:
                // Ничего не делаем для void
                break;
        }
    }

    // Объявляем переменную в текущей области видимости
    executionContext.declareVariable(varDecl.name, value);
}

void Interpreter::visit(FunctionDeclaration& funcDecl) {
    logger.log(LogLevel::DEBUG, "Посещение узла FunctionDeclaration: " + funcDecl.name);

    // Функции уже зарегистрированы в глобальном контексте в visit(Program&)
    // Здесь мы просто выполняем тело функции, если оно есть
    if (funcDecl.body) {
        funcDecl.body->accept(*this);
    }
}

void Interpreter::visit(BlockStatement& block) {
    logger.log(LogLevel::DEBUG, "Посещение узла BlockStatement");

    // Входим в новую область видимости
    executionContext.enterScope();

    // Выполняем все операторы в блоке
    for (const auto& stmt : block.statements) {
        stmt->accept(*this);
    }

    // Выходим из области видимости
    executionContext.exitScope();
}

void Interpreter::visit(ExpressionStatement& exprStmt) {
    logger.log(LogLevel::DEBUG, "Посещение узла ExpressionStatement");

    // Вычисляем выражение
    if (exprStmt.expression) {
        evaluateExpression(exprStmt.expression.get());
    }
}

void Interpreter::visit(IfStatement& ifStmt) {
    logger.log(LogLevel::DEBUG, "Посещение узла IfStatement");

    // Вычисляем условие
    Value condition = evaluateExpression(ifStmt.condition.get());

    // Если условие истинно, выполняем then-ветвь, иначе else-ветвь
    if (condition.isTruthy()) {
        if (ifStmt.thenBranch) {
            ifStmt.thenBranch->accept(*this);
        }
    } else {
        if (ifStmt.elseBranch) {
            ifStmt.elseBranch->accept(*this);
        }
    }
}

void Interpreter::visit(WhileStatement& whileStmt) {
    logger.log(LogLevel::DEBUG, "Посещение узла WhileStatement");

    // Пока условие истинно, выполняем тело цикла
    while (true) {
        Value condition = evaluateExpression(whileStmt.condition.get());
        if (!condition.isTruthy()) {
            break;
        }

        if (whileStmt.body) {
            whileStmt.body->accept(*this);
        }
    }
}

void Interpreter::visit(ForStatement& forStmt) {
    logger.log(LogLevel::DEBUG, "Посещение узла ForStatement");

    // Выполняем инициализацию
    if (forStmt.initializer) {
        evaluateExpression(forStmt.initializer.get());
    }

    // Цикл while
    while (true) {
        // Проверяем условие
        if (forStmt.condition) {
            Value condition = evaluateExpression(forStmt.condition.get());
            if (!condition.isTruthy()) {
                break;
            }
        }

        // Выполняем тело цикла
        if (forStmt.body) {
            forStmt.body->accept(*this);
        }

        // Выполняем инкремент
        if (forStmt.increment) {
            evaluateExpression(forStmt.increment.get());
        }
    }
}

void Interpreter::visit(ReturnStatement& returnStmt) {
    logger.log(LogLevel::DEBUG, "Посещение узла ReturnStatement");

    // Вычисляем выражение возврата
    if (returnStmt.expression) {
        Value returnValue = evaluateExpression(returnStmt.expression.get());
        // Сохраняем значение возврата для передачи вызывающей функции
        lastEvaluatedValue = returnValue;
    } else {
        // Возвращаем void значение
        lastEvaluatedValue = Value();
    }
}

void Interpreter::visit(IntegerLiteral& intLiteral) {
    logger.log(LogLevel::DEBUG, "Посещение узла IntegerLiteral: " + std::to_string(intLiteral.value));

    // Сохраняем значение литерала для возврата
    lastEvaluatedValue = Value(intLiteral.value);
}

void Interpreter::visit(FloatLiteral& floatLiteral) {
    logger.log(LogLevel::DEBUG, "Посещение узла FloatLiteral: " + std::to_string(floatLiteral.value));

    // Сохраняем значение литерала для возврата
    lastEvaluatedValue = Value(floatLiteral.value);
}

void Interpreter::visit(CharLiteral& charLiteral) {
    logger.log(LogLevel::DEBUG, "Посещение узла CharLiteral: " + std::string(1, charLiteral.value));

    // Сохраняем значение литерала для возврата
    lastEvaluatedValue = Value(charLiteral.value);
}

void Interpreter::visit(StringLiteral& stringLiteral) {
    logger.log(LogLevel::DEBUG, "Посещение узла StringLiteral: " + stringLiteral.value);

    // Сохраняем значение литерала для возврата
    // Для строк используем указатель на строку
    lastEvaluatedValue = Value(const_cast<char*>(stringLiteral.value.c_str()));
}

void Interpreter::visit(Identifier& identifier) {
    logger.log(LogLevel::DEBUG, "Посещение узла Identifier: " + identifier.name);

    // Получаем значение переменной из контекста выполнения
    Value value = executionContext.getVariable(identifier.name);
    lastEvaluatedValue = value;
}

void Interpreter::visit(BinaryExpression& binaryExpr) {
    logger.log(LogLevel::DEBUG, "Посещение узла BinaryExpression");

    // Вычисляем левый и правый операнды
    Value left = evaluateExpression(binaryExpr.left.get());
    Value right = evaluateExpression(binaryExpr.right.get());

    // Применяем операцию
    switch (binaryExpr.op) {
        case BinaryExpression::Operator::ADD:
            lastEvaluatedValue = left + right;
            break;
        case BinaryExpression::Operator::SUB:
            lastEvaluatedValue = left - right;
            break;
        case BinaryExpression::Operator::MUL:
            lastEvaluatedValue = left * right;
            break;
        case BinaryExpression::Operator::DIV:
            lastEvaluatedValue = left / right;
            break;
        case BinaryExpression::Operator::MOD:
            lastEvaluatedValue = left % right;
            break;
        case BinaryExpression::Operator::EQ:
            lastEvaluatedValue = Value(static_cast<int>(left == right));
            break;
        case BinaryExpression::Operator::NE:
            lastEvaluatedValue = Value(static_cast<int>(left != right));
            break;
        case BinaryExpression::Operator::LT:
            lastEvaluatedValue = Value(static_cast<int>(left < right));
            break;
        case BinaryExpression::Operator::GT:
            lastEvaluatedValue = Value(static_cast<int>(left > right));
            break;
        case BinaryExpression::Operator::LE:
            lastEvaluatedValue = Value(static_cast<int>(left <= right));
            break;
        case BinaryExpression::Operator::GE:
            lastEvaluatedValue = Value(static_cast<int>(left >= right));
            break;
        case BinaryExpression::Operator::LOGICAL_AND:
            lastEvaluatedValue = left && right;
            break;
        case BinaryExpression::Operator::LOGICAL_OR:
            lastEvaluatedValue = left || right;
            break;
        case BinaryExpression::Operator::ASSIGN:
        {
            // Присваивание значения переменной
            if (auto identifier = dynamic_cast<Identifier*>(binaryExpr.left.get())) {
                executionContext.setVariable(identifier->name, right);
                lastEvaluatedValue = right;
            } else {
                logger.log(LogLevel::ERROR, "Cannot assign to non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case BinaryExpression::Operator::ADD_ASSIGN:
        {
            if (auto identifier = dynamic_cast<Identifier*>(binaryExpr.left.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue + right;
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot assign to non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case BinaryExpression::Operator::SUB_ASSIGN:
        {
            if (auto identifier = dynamic_cast<Identifier*>(binaryExpr.left.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue - right;
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot assign to non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case BinaryExpression::Operator::MUL_ASSIGN:
        {
            if (auto identifier = dynamic_cast<Identifier*>(binaryExpr.left.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue * right;
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot assign to non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case BinaryExpression::Operator::DIV_ASSIGN:
        {
            if (auto identifier = dynamic_cast<Identifier*>(binaryExpr.left.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue / right;
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot assign to non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
    }
}


void Interpreter::visit(UnaryExpression& unaryExpr) {
    logger.log(LogLevel::DEBUG, "Посещение узла UnaryExpression");

    // Вычисляем операнд
    Value operand = evaluateExpression(unaryExpr.operand.get());

    // Применяем унарную операцию
    switch (unaryExpr.op) {
        case UnaryExpression::Operator::PLUS:
            lastEvaluatedValue = +operand;
            break;
        case UnaryExpression::Operator::MINUS:
            lastEvaluatedValue = -operand;
            break;
        case UnaryExpression::Operator::LOGICAL_NOT:
            lastEvaluatedValue = !operand;
            break;
        case UnaryExpression::Operator::ADDRESS:
        {
            // Операция взятия адреса
            if (auto identifier = dynamic_cast<Identifier*>(unaryExpr.operand.get())) {
                // Для простоты будем использовать имя переменной как "адрес"
                // В реальной реализации это будет указатель на область памяти
                // Используем хэш имени как "адрес"
                std::hash<std::string> hasher;
                void* address = reinterpret_cast<void*>(hasher(identifier->name));
                lastEvaluatedValue = Value(address);
            } else {
                logger.log(LogLevel::ERROR, "Cannot take address of non-variable");
                lastEvaluatedValue = Value(static_cast<void*>(nullptr));
            }
        }
            break;
        case UnaryExpression::Operator::DEREFERENCE:
        {
            // Операция разыменования
            // В упрощенной реализации будем считать, что значение указателя
            // содержит имя переменной
            void* pointer = operand.asPointer();
            if (pointer != nullptr) {
                // В реальной реализации здесь будет доступ к памяти по адресу
                // Пока что просто возвращаем 0 как заглушку
                lastEvaluatedValue = Value(0);
            } else {
                logger.log(LogLevel::ERROR, "Cannot dereference null pointer");
                lastEvaluatedValue = Value(0);
            }
        }
            break;
        case UnaryExpression::Operator::PRE_INCREMENT:
        {
            if (auto identifier = dynamic_cast<Identifier*>(unaryExpr.operand.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue + Value(1);
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot increment non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case UnaryExpression::Operator::PRE_DECREMENT:
        {
            if (auto identifier = dynamic_cast<Identifier*>(unaryExpr.operand.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue - Value(1);
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = newValue;
            } else {
                logger.log(LogLevel::ERROR, "Cannot decrement non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case UnaryExpression::Operator::POST_INCREMENT:
        {
            if (auto identifier = dynamic_cast<Identifier*>(unaryExpr.operand.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue + Value(1);
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = currentValue; // Возвращаем старое значение
            } else {
                logger.log(LogLevel::ERROR, "Cannot increment non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
        case UnaryExpression::Operator::POST_DECREMENT:
        {
            if (auto identifier = dynamic_cast<Identifier*>(unaryExpr.operand.get())) {
                Value currentValue = executionContext.getVariable(identifier->name);
                Value newValue = currentValue - Value(1);
                executionContext.setVariable(identifier->name, newValue);
                lastEvaluatedValue = currentValue; // Возвращаем старое значение
            } else {
                logger.log(LogLevel::ERROR, "Cannot decrement non-variable");
                lastEvaluatedValue = Value();
            }
        }
            break;
    }
}

void Interpreter::visit(CallExpression& callExpr) {
    logger.log(LogLevel::DEBUG, "Посещение узла CallExpression: " + callExpr.functionName);

    // Вычисляем аргументы
    std::vector<Value> arguments;
    for (const auto& arg : callExpr.arguments) {
        arguments.push_back(evaluateExpression(arg.get()));
    }

    // Вызываем функцию
    callFunction(callExpr.functionName, arguments);
}

void Interpreter::visit(MemoExpression& memoExpr) {
    logger.log(LogLevel::DEBUG, "Посещение узла MemoExpression");

    // Вычисляем выражение с мемоизацией
    // Для простоты реализации будем использовать инкрементную мемоизацию по умолчанию
    if (incrementalMemoizer) {
        // Создаем уникальный ключ для мемоизированного выражения
        // В реальной реализации это может быть хэш выражения или его строковое представление
        std::string expressionKey = "memo_expr_" + std::to_string(reinterpret_cast<uintptr_t>(&memoExpr));

        // Создаем вектор аргументов (в данном случае пустой, так как выражение не имеет параметров)
        std::vector<Value> arguments;

        // Создаем вычисление
        auto computation = [this, &memoExpr]() -> Value {
            return evaluateExpression(memoExpr.expression.get());
        };

        // Вызываем мемоизированную функцию
        Value result = incrementalMemoizer->callMemoizedFunction(expressionKey, arguments, computation);
        lastEvaluatedValue = result;
    } else {
        // Если мемоизатор не доступен, просто вычисляем выражение
        Value result = evaluateExpression(memoExpr.expression.get());
        lastEvaluatedValue = result;
    }
}

void Interpreter::visit(ArrayIndexExpression& arrayIndexExpr) {
    logger.log(LogLevel::DEBUG, "Посещение узла ArrayIndexExpression");

    // Получаем имя массива и индекс
    if (auto identifier = dynamic_cast<Identifier*>(arrayIndexExpr.array.get())) {
        std::string arrayName = identifier->name;

        // Вычисляем индекс
        Value indexValue = evaluateExpression(arrayIndexExpr.index.get());
        int index = indexValue.asInt();

        // Получаем элемент массива
        try {
            Value element = executionContext.getArrayElement(arrayName, index);
            lastEvaluatedValue = element;
        } catch (const std::exception& e) {
            logger.log(LogLevel::ERROR, "Ошибка доступа к массиву: " + std::string(e.what()));
            lastEvaluatedValue = Value();
        }
    } else {
        logger.log(LogLevel::ERROR, "Неверное выражение для индексации массива");
        lastEvaluatedValue = Value();
    }
}

// Вспомогательные методы
Value Interpreter::evaluateExpression(Expression* expr) {
    if (!expr) {
        return Value();
    }

    // Посещаем выражение для вычисления
    expr->accept(*this);

    // Возвращаем последнее вычисленное значение
    return lastEvaluatedValue;
}

void Interpreter::executeStatement(Statement* stmt) {
    if (!stmt) {
        return;
    }

    // Посещаем оператор для выполнения
    stmt->accept(*this);
}

Value Interpreter::callFunction(const std::string& name, const std::vector<Value>& arguments) {
    logger.log(LogLevel::DEBUG, "Вызов функции: " + name);

    // Проверяем, есть ли функция в глобальном контексте
    if (!globalContext.hasFunction(name)) {
        logger.log(LogLevel::ERROR, "Функция не найдена: " + name);
        return Value();
    }

    // Проверяем глубину рекурсии
    if (callDepth >= MAX_CALL_DEPTH) {
        logger.log(LogLevel::ERROR, "Превышена максимальная глубина рекурсии при вызове функции: " + name);
        return Value();
    }

    FunctionDeclaration* funcDecl = globalContext.getFunction(name);

    // Увеличиваем счетчик глубины вызовов
    callDepth++;

    // Создаем новую область видимости для параметров функции
    executionContext.enterScope();

    // Объявляем параметры функции как локальные переменные
    for (size_t i = 0; i < funcDecl->parameters.size() && i < arguments.size(); ++i) {
        const std::string& paramName = funcDecl->parameters[i].second;
        executionContext.declareVariable(paramName, arguments[i]);
    }

    // Если функция помечена как мемоизированная, используем соответствующую систему мемоизации
    Value result;
    if (funcDecl->isMemoized) {
        // Определяем, какую систему мемоизации использовать
        // В данном случае мы будем использовать инкрементную мемоизацию по умолчанию
        // Для STM мемоизации можно использовать специальный синтаксис или атрибуты

        if (incrementalMemoizer) {
            // Используем инкрементную мемоизацию
            auto computation = [this, funcDecl]() -> Value {
                // Выполняем тело функции
                if (funcDecl->body) {
                    funcDecl->body->accept(*this);
                }
                // Возвращаем значение из return statement
                return lastEvaluatedValue;
            };

            // Получаем статистику до вызова
            auto beforeStats = incrementalMemoizer->getStatistics();
            result = incrementalMemoizer->callMemoizedFunction(funcDecl->name, arguments, computation);
            // Получаем статистику после вызова
            auto afterStats = incrementalMemoizer->getStatistics();

            // Выводим информацию об эффективности
            int totalCalls = afterStats.first - beforeStats.first;
            int cacheHits = afterStats.second - beforeStats.second;
            logger.log(LogLevel::INFO, "Инкрементная мемоизация для функции " + funcDecl->name +
                                       ": всего вызовов = " + std::to_string(totalCalls) +
                                       ", попаданий в кэш = " + std::to_string(cacheHits));
        } else if (stmMemoizer) {
            // Используем STM мемоизацию
            auto computation = [this, funcDecl](int transactionId) -> Value {
                // Выполняем тело функции
                if (funcDecl->body) {
                    funcDecl->body->accept(*this);
                }
                // Возвращаем значение из return statement
                return lastEvaluatedValue;
            };

            // Для STM мемоизации нам нужно создать транзакцию
            // Поскольку STM система ожидает функцию с int параметром,
            // мы создаем адаптер
            std::function<Value(int)> stmComputation = computation;

            // Получаем статистику до вызова
            auto beforeStats = stmMemoizer->getStatistics();
            // STM система мемоизации требует функцию с int параметром
            // Мы создаем обертку, которая игнорирует этот парамет
            result = stmMemoizer->callMemoizedFunction(funcDecl->name, arguments, stmComputation);
            // Получаем статистику после вызова
            auto afterStats = stmMemoizer->getStatistics();

            // Выводим информацию об эффективности
            int totalCalls = afterStats.first - beforeStats.first;
            int cacheHits = afterStats.second - beforeStats.second;
            logger.log(LogLevel::INFO, "STM мемоизация для функции " + funcDecl->name +
                                       ": всего вызовов = " + std::to_string(totalCalls) +
                                       ", попаданий в кэш = " + std::to_string(cacheHits));
        }
    } else {
        // Обычный вызов функции без мемоизации
        if (funcDecl->body) {
            funcDecl->body->accept(*this);
        }

        // Возвращаем значение из return statement
        result = lastEvaluatedValue;
    }

    // Выходим из области видимости параметров функции
    executionContext.exitScope();

    // Уменьшаем счетчик глубины вызовов
    callDepth--;

    return result;
}