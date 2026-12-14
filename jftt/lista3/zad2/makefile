ANTLR_JAR = antlr-4.13.2-complete.jar
ANTLR_URL = https://www.antlr.org/download/$(ANTLR_JAR)

all: Main.class

$(ANTLR_JAR):
	curl -O $(ANTLR_URL)

GFCalcParser.java: GFCalc.g4 $(ANTLR_JAR)
	java -jar $(ANTLR_JAR) -visitor GFCalc.g4

Main.class: GFCalcParser.java EvalVisitor.java Main.java
	javac -cp .:$(ANTLR_JAR) *.java

run: all
	java -cp .:$(ANTLR_JAR) Main

clean:
	rm -f *.class GFCalc*.java GFCalc*.tokens GFCalc*.interp