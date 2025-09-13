#!/bin/bash

# RISC-V Photon Correlator Build Script
# This script provides an easy way to build and test the project

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Function to check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Function to check RISC-V toolchain
check_riscv_toolchain() {
    print_status "Checking RISC-V toolchain..."
    
    if command_exists riscv64-unknown-elf-gcc; then
        print_success "RISC-V GCC found: $(riscv64-unknown-elf-gcc --version | head -n1)"
    else
        print_error "RISC-V GCC not found. Please install RISC-V toolchain."
        print_status "You can install it from: https://github.com/riscv/riscv-gnu-toolchain"
        exit 1
    fi
    
    if command_exists riscv64-unknown-elf-gdb; then
        print_success "RISC-V GDB found: $(riscv64-unknown-elf-gdb --version | head -n1)"
    else
        print_warning "RISC-V GDB not found. Debugging will not be available."
    fi
}

# Function to create build directory
create_build_dir() {
    print_status "Creating build directory..."
    mkdir -p build
    print_success "Build directory created"
}

# Function to clean build
clean_build() {
    print_status "Cleaning build directory..."
    make clean
    print_success "Build cleaned"
}

# Function to build project
build_project() {
    print_status "Building project..."
    make all
    print_success "Project built successfully"
}

# Function to run tests
run_tests() {
    print_status "Running tests..."
    make test
    print_success "Tests completed"
}

# Function to run simulation
run_simulation() {
    print_status "Running simulation..."
    make sim
    print_success "Simulation completed"
}

# Function to show help
show_help() {
    echo "RISC-V Photon Correlator Build Script"
    echo "====================================="
    echo ""
    echo "Usage: $0 [OPTION]"
    echo ""
    echo "Options:"
    echo "  build     - Build the project"
    echo "  test      - Build and run tests"
    echo "  sim       - Build and run simulation"
    echo "  clean     - Clean build directory"
    echo "  all       - Clean, build, test, and simulate"
    echo "  help      - Show this help message"
    echo ""
    echo "Examples:"
    echo "  $0 build"
    echo "  $0 test"
    echo "  $0 all"
}

# Main script logic
main() {
    # Check if we're in the right directory
    if [ ! -f "Makefile" ]; then
        print_error "Makefile not found. Please run this script from the project root directory."
        exit 1
    fi
    
    # Check RISC-V toolchain
    check_riscv_toolchain
    
    # Create build directory
    create_build_dir
    
    # Parse command line arguments
    case "${1:-build}" in
        "build")
            build_project
            ;;
        "test")
            build_project
            run_tests
            ;;
        "sim")
            build_project
            run_simulation
            ;;
        "clean")
            clean_build
            ;;
        "all")
            clean_build
            build_project
            run_tests
            run_simulation
            ;;
        "help"|"-h"|"--help")
            show_help
            ;;
        *)
            print_error "Unknown option: $1"
            show_help
            exit 1
            ;;
    esac
    
    print_success "Script completed successfully"
}

# Run main function with all arguments
main "$@"
