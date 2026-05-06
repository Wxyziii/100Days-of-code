/**
 * Day 96: Command Line Argument Parser
 * 
 * This program implements a command line argument parser that handles:
 * - Positional arguments
 * - Short options (-v)
 * - Long options (--verbose)
 * - Options with values (--name=value or -n value)
 * - Automatic help generation
 */

#include <iostream>
#include <string>
#include <vector>
#include "ArgParser.hpp"

// ============================================
// Demo: Basic Argument Parsing
// ============================================
void demoBasicParsing() {
    std::cout << "\n=== Basic Argument Parsing Demo ===\n\n";
    
    // Simulate command line arguments
    const char* argv[] = {
        "myapp",
        "-v",
        "--name=John",
        "-c", "5",
        "input.txt",
        "output.txt"
    };
    int argc = sizeof(argv) / sizeof(argv[0]);
    
    std::cout << "Simulated command line:\n  ";
    for (int i = 0; i < argc; ++i) {
        std::cout << argv[i] << " ";
    }
    std::cout << "\n\n";
    
    // TODO: Create parser and define arguments
    ArgParser parser("myapp", "A demonstration of argument parsing.");
    
    parser.addFlag("verbose", 'v', "Enable verbose output");
    parser.addOption("name", 'n', "User name", "Guest");
    parser.addIntOption("count", 'c', "Iteration count", 1);
    parser.addPositional("input", "Input file path", true);
    parser.addPositional("output", "Output file path", false);
    
    // Parse arguments
    bool success = parser.parse(argc, const_cast<char**>(argv));
    
    if (!success) {
        std::cout << "Parse errors:\n";
        parser.printErrors();
    } else {
        std::cout << "Parsed successfully!\n\n";
        std::cout << "Values:\n";
        std::cout << "  verbose: " << (parser.getFlag("verbose") ? "true" : "false") << "\n";
        std::cout << "  name: " << parser.getString("name") << "\n";
        std::cout << "  count: " << parser.getInt("count") << "\n";
        std::cout << "  input: " << parser.getPositional(0) << "\n";
        std::cout << "  output: " << parser.getPositional(1) << "\n";
    }
}

// ============================================
// Demo: Help Generation
// ============================================
void demoHelpGeneration() {
    std::cout << "\n=== Help Generation Demo ===\n\n";
    
    ArgParser parser("imgconvert", "Convert images between formats.");
    
    parser.addFlag("verbose", 'v', "Enable verbose output");
    parser.addFlag("overwrite", 'f', "Force overwrite existing files");
    parser.addOption("format", 'o', "Output format (png, jpg, gif)", "png");
    parser.addIntOption("quality", 'q', "JPEG quality (1-100)", 85);
    parser.addOption("resize", 'r', "Resize dimensions (WxH)");
    parser.addPositional("input", "Input image file", true);
    parser.addPositional("output", "Output image file", false);
    parser.addFlag("help", 'h', "Show this help message");
    
    parser.printHelp();
}

// ============================================
// Demo: Error Handling
// ============================================
void demoErrorHandling() {
    std::cout << "\n=== Error Handling Demo ===\n\n";
    
    // Test with missing required argument
    const char* argv1[] = { "myapp", "-v" };  // Missing required input
    
    ArgParser parser1("myapp", "Test application");
    parser1.addFlag("verbose", 'v', "Verbose mode");
    parser1.addPositional("input", "Input file", true);  // Required
    
    std::cout << "Test 1: Missing required argument\n";
    std::cout << "  Command: myapp -v\n";
    // bool success = parser1.parse(2, const_cast<char**>(argv1));
    // if (!success) {
    //     parser1.printErrors();
    // }
    std::cout << "  TODO: Implement required argument validation\n\n";
    
    // Test with unknown option
    const char* argv2[] = { "myapp", "--unknown", "input.txt" };
    
    ArgParser parser2("myapp", "Test application");
    parser2.addPositional("input", "Input file", true);
    
    std::cout << "Test 2: Unknown option\n";
    std::cout << "  Command: myapp --unknown input.txt\n";
    // parser2.parse(3, const_cast<char**>(argv2));
    // parser2.printErrors();
    std::cout << "  TODO: Implement unknown option detection\n";
}

// ============================================
// Demo: Different Option Formats
// ============================================
void demoOptionFormats() {
    std::cout << "\n=== Option Formats Demo ===\n\n";
    
    std::cout << "Supported formats:\n\n";
    
    std::cout << "Flags (boolean):\n";
    std::cout << "  -v              Short flag\n";
    std::cout << "  --verbose       Long flag\n";
    std::cout << "  -abc            Combined short flags (= -a -b -c)\n\n";
    
    std::cout << "Options with values:\n";
    std::cout << "  -n value        Short option with separate value\n";
    std::cout << "  -nvalue         Short option with attached value\n";
    std::cout << "  --name value    Long option with separate value\n";
    std::cout << "  --name=value    Long option with = separator\n\n";
    
    std::cout << "Special:\n";
    std::cout << "  --              End of options (everything after is positional)\n";
    std::cout << "  -               Often used for stdin/stdout\n\n";
    
    // Demonstrate different formats
    std::vector<std::vector<const char*>> testCases = {
        { "app", "-n", "Alice" },
        { "app", "-nBob" },
        { "app", "--name", "Charlie" },
        { "app", "--name=David" },
    };
    
    for (const auto& args : testCases) {
        std::cout << "Command: ";
        for (const auto& arg : args) {
            std::cout << arg << " ";
        }
        std::cout << "\n";
        
        ArgParser parser("app", "");
        parser.addOption("name", 'n', "Name option");
        // parser.parse(args.size(), const_cast<char**>(args.data()));
        // std::cout << "  name = " << parser.getString("name") << "\n";
        std::cout << "  TODO: Parse and show result\n";
    }
}

// ============================================
// Demo: Real-World Example
// ============================================
void demoRealWorld() {
    std::cout << "\n=== Real-World Example Demo ===\n\n";
    
    std::cout << "Example: File backup utility\n\n";
    
    ArgParser parser("backup", 
        "Backup files and directories to a destination.");
    
    // Positional arguments
    parser.addPositional("source", "Source file or directory to backup", true);
    parser.addPositional("destination", "Backup destination path", true);
    
    // Options
    parser.addFlag("recursive", 'r', "Recursively backup directories");
    parser.addFlag("verbose", 'v', "Show detailed progress");
    parser.addFlag("dry-run", 'n', "Show what would be done without doing it");
    parser.addFlag("preserve", 'p', "Preserve file permissions and timestamps");
    parser.addOption("exclude", 'x', "Exclude files matching pattern");
    parser.addIntOption("compress", 'z', "Compression level (0-9)", 0);
    parser.addOption("log", 'l', "Write log to file");
    parser.addFlag("help", 'h', "Show this help message");
    
    std::cout << "Generated help:\n";
    std::cout << "===============\n";
    parser.printHelp();
    
    // Simulate usage
    std::cout << "\nExample usage:\n";
    std::cout << "  backup -rv --compress=5 /home/user /backup/user\n";
    std::cout << "  backup --dry-run -x '*.tmp' ./project ./backup\n";
}

// ============================================
// Demo: Subcommands (Bonus)
// ============================================
void demoSubcommands() {
    std::cout << "\n=== Subcommands Demo (Bonus) ===\n\n";
    
    std::cout << "Git-style subcommand pattern:\n\n";
    std::cout << "  myapp <subcommand> [options] [arguments]\n\n";
    
    std::cout << "Example commands:\n";
    std::cout << "  myapp init --template=basic\n";
    std::cout << "  myapp add -f file.txt\n";
    std::cout << "  myapp commit -m \"Initial commit\"\n";
    std::cout << "  myapp push --force origin main\n\n";
    
    std::cout << "Implementation approach:\n";
    std::cout << "  1. Parse first non-option argument as subcommand\n";
    std::cout << "  2. Create separate ArgParser for each subcommand\n";
    std::cout << "  3. Pass remaining arguments to subcommand parser\n\n";
    
    std::cout << "TODO: Implement subcommand support\n";
}

// ============================================
// Main
// ============================================
int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << "   Day 96: Command Line Argument Parser\n";
    std::cout << "========================================\n";
    
    // If real arguments provided, parse them
    if (argc > 1) {
        std::cout << "\nParsing provided arguments:\n";
        
        ArgParser parser("Day96_ArgParser", "Argument parser demonstration");
        parser.addFlag("verbose", 'v', "Verbose mode");
        parser.addFlag("help", 'h', "Show help");
        parser.addOption("name", 'n', "Your name");
        parser.addIntOption("count", 'c', "Count", 1);
        parser.addPositional("input", "Input file", false);
        
        if (parser.parse(argc, argv)) {
            if (parser.getFlag("help")) {
                parser.printHelp();
                return 0;
            }
            
            std::cout << "Verbose: " << parser.getFlag("verbose") << "\n";
            std::cout << "Name: " << parser.getString("name") << "\n";
            std::cout << "Count: " << parser.getInt("count") << "\n";
            std::cout << "Input: " << parser.getPositional(0) << "\n";
        } else {
            parser.printErrors();
            return 1;
        }
    }
    
    // Run demos
    demoBasicParsing();
    demoHelpGeneration();
    demoOptionFormats();
    demoErrorHandling();
    demoRealWorld();
    demoSubcommands();
    
    std::cout << "\n========================================\n";
    std::cout << "   Argument Parser Features:\n";
    std::cout << "   - Positional arguments\n";
    std::cout << "   - Short/long options\n";
    std::cout << "   - Automatic help generation\n";
    std::cout << "   - Type conversion\n";
    std::cout << "========================================\n";
    
    return 0;
}
