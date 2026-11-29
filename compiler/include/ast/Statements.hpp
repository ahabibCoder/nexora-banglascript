#pragma once
#include "ast/AST.hpp"
#include "ast/Expressions.hpp"
#include <string>
#include <vector>

namespace banglascript {

class StatementNode : public ASTNode {
public:
    explicit StatementNode(ASTNodeType type, SourceSpan span = SourceSpan())
        : ASTNode(type, std::move(span)) {}
};

using StmtPtr = std::unique_ptr<StatementNode>;

class ExprStmt : public StatementNode {
public:
    explicit ExprStmt(ExprPtr expr, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::ExprStmt, std::move(span)), expression_(std::move(expr)) {}

    ExpressionNode* getExpression() const { return expression_.get(); }

    void accept(ASTVisitor& visitor) override;

private:
    ExprPtr expression_;
};

class BlockStmt : public StatementNode {
public:
    explicit BlockStmt(std::vector<StmtPtr> stmts, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::BlockStmt, std::move(span)), statements_(std::move(stmts)) {}

    const std::vector<StmtPtr>& getStatements() const { return statements_; }

    void accept(ASTVisitor& visitor) override;

private:
    std::vector<StmtPtr> statements_;
};

class VarDeclStmt : public StatementNode {
public:
    VarDeclStmt(DataType type, std::string name, ExprPtr init = nullptr, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::VarDecl, std::move(span)),
          varType_(type), name_(std::move(name)), initializer_(std::move(init)) {}

    DataType getVarType() const { return varType_; }
    void setVarType(DataType type) { varType_ = type; }
    const std::string& getName() const { return name_; }
    ExpressionNode* getInitializer() const { return initializer_.get(); }
    bool hasInitializer() const { return initializer_ != nullptr; }

    void accept(ASTVisitor& visitor) override;

private:
    DataType varType_;
    std::string name_;
    ExprPtr initializer_;
};

class ArrayDeclStmt : public StatementNode {
public:
    ArrayDeclStmt(DataType elemType, std::string name, std::vector<int> dimensions,
                  std::vector<ExprPtr> initializers = {}, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::ArrayDecl, std::move(span)),
          elemType_(elemType), name_(std::move(name)),
          dimensions_(std::move(dimensions)), initializers_(std::move(initializers)) {}

    DataType getElementType() const { return elemType_; }
    const std::string& getName() const { return name_; }
    const std::vector<int>& getDimensions() const { return dimensions_; }
    const std::vector<ExprPtr>& getInitializers() const { return initializers_; }
    bool hasInitializers() const { return !initializers_.empty(); }

    void accept(ASTVisitor& visitor) override;

private:
    DataType elemType_;
    std::string name_;
    std::vector<int> dimensions_;
    std::vector<ExprPtr> initializers_;
};

class IfStmt : public StatementNode {
public:
    IfStmt(ExprPtr condition, StmtPtr thenBranch, StmtPtr elseBranch = nullptr, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::IfStmt, std::move(span)),
          condition_(std::move(condition)), thenBranch_(std::move(thenBranch)), elseBranch_(std::move(elseBranch)) {}

    ExpressionNode* getCondition() const { return condition_.get(); }
    StatementNode* getThenBranch() const { return thenBranch_.get(); }
    StatementNode* getElseBranch() const { return elseBranch_.get(); }
    bool hasElseBranch() const { return elseBranch_ != nullptr; }

    void accept(ASTVisitor& visitor) override;

private:
    ExprPtr condition_;
    StmtPtr thenBranch_;
    StmtPtr elseBranch_;
};

class WhileStmt : public StatementNode {
public:
    WhileStmt(ExprPtr condition, StmtPtr body, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::WhileStmt, std::move(span)),
          condition_(std::move(condition)), body_(std::move(body)) {}

    ExpressionNode* getCondition() const { return condition_.get(); }
    StatementNode* getBody() const { return body_.get(); }

    void accept(ASTVisitor& visitor) override;

private:
    ExprPtr condition_;
    StmtPtr body_;
};

class ForStmt : public StatementNode {
public:
    ForStmt(StmtPtr init, ExprPtr condition, ExprPtr step, StmtPtr body, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::ForStmt, std::move(span)),
          init_(std::move(init)), condition_(std::move(condition)), step_(std::move(step)), body_(std::move(body)) {}

    StatementNode* getInit() const { return init_.get(); }
    ExpressionNode* getCondition() const { return condition_.get(); }
    ExpressionNode* getStep() const { return step_.get(); }
    StatementNode* getBody() const { return body_.get(); }

    void accept(ASTVisitor& visitor) override;

private:
    StmtPtr init_;
    ExprPtr condition_;
    ExprPtr step_;
    StmtPtr body_;
};

class BreakStmt : public StatementNode {
public:
    explicit BreakStmt(SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::BreakStmt, std::move(span)) {}

    void accept(ASTVisitor& visitor) override;
};

class ContinueStmt : public StatementNode {
public:
    explicit ContinueStmt(SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::ContinueStmt, std::move(span)) {}

    void accept(ASTVisitor& visitor) override;
};

class ReturnStmt : public StatementNode {
public:
    explicit ReturnStmt(ExprPtr value = nullptr, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::ReturnStmt, std::move(span)), value_(std::move(value)) {}

    ExpressionNode* getValue() const { return value_.get(); }
    bool hasValue() const { return value_ != nullptr; }

    void accept(ASTVisitor& visitor) override;

private:
    ExprPtr value_;
};

class PrintStmt : public StatementNode {
public:
    explicit PrintStmt(ExprPtr expr, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::PrintStmt, std::move(span)) {
        expressions_.push_back(std::move(expr));
    }

    explicit PrintStmt(std::vector<ExprPtr> exprs, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::PrintStmt, std::move(span)), expressions_(std::move(exprs)) {}

    ExpressionNode* getExpression() const { return expressions_.empty() ? nullptr : expressions_[0].get(); }
    const std::vector<ExprPtr>& getExpressions() const { return expressions_; }

    void accept(ASTVisitor& visitor) override;

private:
    std::vector<ExprPtr> expressions_;
};

class InputStmt : public StatementNode {
public:
    explicit InputStmt(std::string target, SourceSpan span = SourceSpan())
        : StatementNode(ASTNodeType::InputStmt, std::move(span)), target_(std::move(target)) {}

    const std::string& getTarget() const { return target_; }

    void accept(ASTVisitor& visitor) override;

private:
    std::string target_;
};

} // namespace banglascript
