import org.antlr.v4.runtime.*;
import java.io.BufferedReader;
import java.io.InputStreamReader;

public class Main {
    public static void main(String[] args) throws Exception {
        BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
        EvalVisitor visitor = new EvalVisitor();
        String line;

        while ((line = reader.readLine()) != null) {
            CharStream input = CharStreams.fromString(line + "\n");
            GFCalcLexer lexer = new GFCalcLexer(input);
            CommonTokenStream tokens = new CommonTokenStream(lexer);
            GFCalcParser parser = new GFCalcParser(tokens);

            // Replace default ANTLR error printing with an exception so we can catch it per line
            parser.removeErrorListeners();
            parser.addErrorListener(new BaseErrorListener() {
                @Override
                public void syntaxError(Recognizer<?, ?> recognizer, Object offendingSymbol,
                                        int line, int charPositionInLine, String msg, RecognitionException e) {
                    throw new RuntimeException(msg);
                }
            });

            // Also intercept lexer errors (if any unexpected character slips through)
            lexer.removeErrorListeners();
            lexer.addErrorListener(new BaseErrorListener() {
                @Override
                public void syntaxError(Recognizer<?, ?> recognizer, Object offendingSymbol,
                                        int line, int charPositionInLine, String msg, RecognitionException e) {
                    throw new RuntimeException(msg);
                }
            });

            try {
                visitor.visit(parser.line());
            } catch (RuntimeException e) {
                System.out.println("Błąd: " + e.getMessage());
            }
        }
    }
}