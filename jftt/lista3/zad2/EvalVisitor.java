public class EvalVisitor extends GFCalcBaseVisitor<EvalVisitor.Result> {

    public static final long P = 1234577L;

    public record Result(long val, String rpn) {}

    public static long mod(long a) {
        long r = a % P;
        return r < 0 ? r + P : r;
    }

    public static long modPow(long base, long exp) {
        long res = 1;
        base = mod(base);
        while (exp > 0) {
            if ((exp & 1) == 1) res = mod(res * base);
            base = mod(base * base);
            exp >>= 1;
        }
        return res;
    }

    public static long modInv(long a) {
        return modPow(a, P - 2);
    }

    @Override
    public Result visitExprLine(GFCalcParser.ExprLineContext ctx) {
        Result res = visit(ctx.expr());
        if (res != null) {
            System.out.println(res.rpn());
            System.out.println("Wynik: " + mod(res.val()));
        }
        return res;
    }

    @Override
    public Result visitNumberExpr(GFCalcParser.NumberExprContext ctx) {
        long v = mod(Long.parseLong(ctx.NUMB().getText()));
        return new Result(v, String.valueOf(v));
    }

    @Override
    public Result visitUnaryMinusExpr(GFCalcParser.UnaryMinusExprContext ctx) {
        Result inner = visit(ctx.expr());
        long v = mod(-inner.val());
        return new Result(v, String.valueOf(v));
    }

    @Override
    public Result visitPowExpr(GFCalcParser.PowExprContext ctx) {
        Result left = visit(ctx.expr(0));
        Result right = visit(ctx.expr(1));
        long v = (right.val() < 0)
                ? modPow(modInv(left.val()), -right.val())
                : modPow(left.val(), right.val());
        return new Result(v, left.rpn() + " " + right.rpn() + " ^");
    }

    @Override
    public Result visitMulDivExpr(GFCalcParser.MulDivExprContext ctx) {
        Result left = visit(ctx.expr(0));
        Result right = visit(ctx.expr(1));
        String op = ctx.op.getText();

        if (op.equals("*")) {
            long v = mod(left.val() * right.val());
            return new Result(v, left.rpn() + " " + right.rpn() + " *");
        } else {
            if (mod(right.val()) == 0) {
                throw new ArithmeticException("Dzielenie przez zero w GF(1234577)");
            }
            long v = mod(left.val() * modInv(right.val()));
            return new Result(v, left.rpn() + " " + right.rpn() + " /");
        }
    }

    @Override
    public Result visitAddSubExpr(GFCalcParser.AddSubExprContext ctx) {
        Result left = visit(ctx.expr(0));
        Result right = visit(ctx.expr(1));
        String op = ctx.op.getText();

        long v = op.equals("+")
                ? mod(left.val() + right.val())
                : mod(left.val() - right.val());
        return new Result(v, left.rpn() + " " + right.rpn() + " " + op);
    }

    @Override
    public Result visitParensExpr(GFCalcParser.ParensExprContext ctx) {
        return visit(ctx.expr());
    }
}