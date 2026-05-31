#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <algorithm> 
#include <limits> 
#include <iomanip>


const double PI = 3.14159265358979323846;
const int MAX_INPUT_LINES = 100;


struct FoundationData {
    std::string title = "No Title Provided";
    std::string method = "TERZAGHI";
    std::string footingType = "square";
    double B = 0.0;
    double Df = 0.0;
    double c = 0.0;
    double phi = 0.0;
    double gamma = 0.0;
    double FS = 3.0;


    bool has_B = false;
    bool has_Df = false;
    bool has_c = false;
    bool has_phi = false;
    bool has_gamma = false;
    bool has_FS = false;
    bool has_Type = false;


    double Nc = 0.0, Nq = 0.0, Ngamma = 0.0;
    double sc = 0.0, sq = 0.0, sgamma = 0.0;
    double qu = 0.0;
    double qa = 0.0;
};



double degToRad(double degrees) {
    return degrees * (PI / 180.0);
}

double getDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= 0.0) return value;
            std::cout << "Value must be non-negative. Try again.\n";
        }
        else {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

double extractValueByKey(const std::string& line, const std::string& key) {
    size_t pos = line.find(key);
    if (pos != std::string::npos) {
        size_t start = pos + key.length();

        size_t end = line.find_first_of(" \t\n\r,", start);
        if (end == std::string::npos) {
            end = line.length();
        }

        std::string s_value = line.substr(start, end - start);
        try {
            return std::stod(s_value);
        }
        catch (const std::exception& e) {
            return 0.0;
        }
    }
    return -1.0;
}


void parseFlexibleLine(const std::string& line, FoundationData& data) {
    double val;


    if (!data.has_B) {
        val = extractValueByKey(line, "b=");
        if (val != -1.0) { data.B = val; data.has_B = true; }
    }

    if (!data.has_Df) {
        val = extractValueByKey(line, "df=");
        if (val != -1.0) { data.Df = val; data.has_Df = true; }
    }

    if (!data.has_c) {
        val = extractValueByKey(line, "c=");
        if (val != -1.0) { data.c = val; data.has_c = true; }
    }

    if (!data.has_phi) {
        val = extractValueByKey(line, "phi=");
        if (val != -1.0) { data.phi = val; data.has_phi = true; }
    }

    if (!data.has_gamma) {
        val = extractValueByKey(line, "gamma=");
        if (val != -1.0) { data.gamma = val; data.has_gamma = true; }
    }

    if (!data.has_FS) {
        val = extractValueByKey(line, "fs=");
        if (val != -1.0) { data.FS = val; data.has_FS = true; }
    }


    if (!data.has_Type) {
        if (line.find("square") != std::string::npos) {
            data.footingType = "square"; data.has_Type = true;
        }
        else if (line.find("strip") != std::string::npos) {
            data.footingType = "strip"; data.has_Type = true;
        }
        else if (line.find("circle") != std::string::npos) {
            data.footingType = "circle"; data.has_Type = true;
        }
    }
}


bool readInstructions(const std::string& filename, FoundationData& data) {
    std::ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        std::cerr << "ERROR: Could not open input file: " << filename << std::endl;
        return false;
    }

    std::string line;
    int lineCount = 0;

    while (std::getline(inputFile, line) && lineCount < MAX_INPUT_LINES) {
        lineCount++;
        size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line.resize(commentPos);
        }
        std::transform(line.begin(), line.end(), line.begin(), ::tolower);

        std::stringstream ss(line);
        std::string instruction;

        if (ss >> instruction) {
            if (instruction == "title:") {
                std::getline(ss, data.title);
                if (!data.title.empty() && data.title[0] == ' ') {
                    data.title.erase(0, 1);
                }
            }
            else if (instruction == "method:") {
                ss >> data.method;
            }
            else if (instruction == "factor_of_safety:") {

                ss >> data.FS;
                data.has_FS = true;
            }
        }

        parseFlexibleLine(line, data);
    }
    inputFile.close();

    if (!data.has_B || !data.has_Df || !data.has_phi || !data.has_gamma || !data.has_FS || !data.has_c || !data.has_Type) {
        std::cerr << "ERROR: A required parameter was not found in the input file." << std::endl;
        std::cerr << "       Missing B, Df, c, phi, gamma, FS, or Footing Type." << std::endl;
        return false;
    }

    if (data.B <= 0 || data.Df <= 0 || data.phi < 0 || data.FS < 1.0 || data.method != "terzaghi") {
        std::cerr << "ERROR: Input data validation failed (Ensure B, Df, FS are > 0 and 'TERZAGHI' method is used)." << std::endl;
        return false;
    }
    return true;
}



void calculateBearingFactors(double phi_rad, double& Nc, double& Nq, double& Ngamma) {
    if (phi_rad == 0.0) {
        Nq = 1.0; Nc = 5.7; Ngamma = 0.0;
    }
    else {
        double N_phi = std::pow(std::tan(PI / 4.0 + phi_rad / 2.0), 2.0);
        Nq = std::exp(PI * std::tan(phi_rad)) * N_phi;
        Nc = (Nq - 1.0) / std::tan(phi_rad);
        Ngamma = 2.0 * (Nq + 1.0) * std::tan(phi_rad);
    }
}

void calculateShapeFactors(const std::string& type, double& sc, double& sq, double& sgamma) {
    if (type == "strip") { sc = 1.0; sq = 1.0; sgamma = 1.0; }
    else if (type == "square") { sc = 1.3; sq = 1.0; sgamma = 0.8; }
    else if (type == "circle") { sc = 1.3; sq = 1.0; sgamma = 0.6; }
    else { sc = 1.0; sq = 1.0; sgamma = 1.0; }
}

double calculateUltimateCapacity(FoundationData& data) {
    double phi_rad = degToRad(data.phi);
    calculateBearingFactors(phi_rad, data.Nc, data.Nq, data.Ngamma);
    calculateShapeFactors(data.footingType, data.sc, data.sq, data.sgamma);
    double q_surcharge = data.gamma * data.Df;

    double term1_cohesion = data.c * data.Nc * data.sc;
    double term2_surcharge = q_surcharge * data.Nq * data.sq;
    double term3_weight = 0.5 * data.gamma * data.B * data.Ngamma * data.sgamma;

    return term1_cohesion + term2_surcharge + term3_weight;
}

double calculateAllowableCapacity(double qu, double FS) {
    return (FS > 1.0) ? (qu / FS) : 0.0;
}

void writeResults(const std::string& filename, const FoundationData& data) {
    std::ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        std::cerr << "ERROR: Could not open output file: " << filename << std::endl;
        return;
    }

    outputFile << "# Results from Shallow Foundation Analyzer (SFA)" << std::endl;
    outputFile << "TITLE: " << data.title << std::endl;
    outputFile << "METHOD_USED: " << data.method << std::endl;
    outputFile << "FOOTING_TYPE: " << data.footingType << std::endl;
    outputFile << "FOOTING_B (m): " << data.B << std::endl;
    outputFile << "FOOTING_DF (m): " << data.Df << std::endl;
    outputFile << "FACTOR_OF_SAFETY: " << data.FS << std::endl;
    outputFile << "# ---------------------------------" << std::endl;
    outputFile << std::fixed << std::setprecision(3);
    outputFile << "BEARING_FACTORS: Nc=" << data.Nc << ", Nq=" << data.Nq << ", Ngamma=" << data.Ngamma << std::endl;
    outputFile << "SHAPE_FACTORS: sc=" << data.sc << ", sq=" << data.sq << ", sgamma=" << data.sgamma << std::endl;
    outputFile << "# ---------------------------------" << std::endl;
    outputFile << std::fixed << std::setprecision(1);
    outputFile << "ULTIMATE_CAPACITY_QU (kPa): " << data.qu << std::endl;
    outputFile << "ALLOWABLE_CAPACITY_QA (kPa): " << data.qa << std::endl;

    outputFile.close();
}

void getInputInteractively(FoundationData& data) {
    std::cout << "\n--- INTERACTIVE INPUT MODE ---" << std::endl;
    data.title = "Interactive Analysis";
    data.method = "TERZAGHI";

    data.B = getDouble("1. Footing Width (B, meters): "); data.has_B = true;
    data.Df = getDouble("2. Footing Depth (Df, meters): "); data.has_Df = true;

    int typeChoice = 0;
    while (typeChoice < 1 || typeChoice > 3) {
        std::cout << "\n3. Footing Type: (1) SQUARE, (2) STRIP, (3) CIRCLE: ";
        if (std::cin >> typeChoice && typeChoice >= 1 && typeChoice <= 3) {
            if (typeChoice == 1) data.footingType = "square";
            else if (typeChoice == 2) data.footingType = "strip";
            else data.footingType = "circle";
            data.has_Type = true;
        }
        else {
            std::cout << "Invalid choice. Please enter 1, 2, or 3.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    data.c = getDouble("4. Cohesion (c, kPa): "); data.has_c = true;
    data.phi = getDouble("5. Friction Angle (phi, degrees): "); data.has_phi = true;
    data.gamma = getDouble("6. Unit Weight (gamma, kN/m^3): "); data.has_gamma = true;

    data.FS = getDouble("7. Factor of Safety (FS, typically 2.5 to 3.0): "); data.has_FS = true;
}



int main() {
    std::cout << "\n========================================================" << std::endl;
    std::cout << "      SHALLOW FOUNDATION ANALYZER         " << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    FoundationData data;
    const std::string inputFile = "foundation.txt";
    const std::string outputFile = "results.txt";
    char choice = ' ';

    std::cout << "   SELECT INPUT MODE:" << std::endl;
    std::cout << "   [F]File: Read data from '" << inputFile << "'." << std::endl;
    std::cout << "   [I]Interactive: Input data directly via keyboard." << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    std::cout << "   Enter F or I: ";
    if (!(std::cin >> choice)) {
        std::cout << "\n! Input Error. Exiting." << std::endl;
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


    bool inputSuccess = false;
    if (std::tolower(choice) == 'f') {
        std::cout << "\n--- READING FILE INPUT ---" << std::endl;
        inputSuccess = readInstructions(inputFile, data);
        if (inputSuccess) {
            std::cout << "   File read complete." << std::endl;
        }
    }
    else if (std::tolower(choice) == 'i') {
        getInputInteractively(data);
        inputSuccess = true;
    }
    else {
        std::cerr << "\n! Invalid Choice. Exiting program." << std::endl;
        std::cout << "Press ENTER to close...";
        std::cin.get();
        return 1;
    }


    if (!inputSuccess) {
        std::cerr << "\n========================================================" << std::endl;
        std::cerr << "       !!! ANALYSIS FAILED: INPUT ERROR !!!" << std::endl;
        std::cerr << "========================================================" << std::endl;
        std::cout << "Please check input file contents or interactive entries." << std::endl;
        std::cout << "Press ENTER to close...";
        std::cin.get();
        return 1;
    }

    std::cout << "\n========================================================" << std::endl;
    std::cout << "         ANALYSIS INITIATED: INPUT SUMMARY" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    std::cout << "   > Footing: " << data.footingType << ", B=" << data.B << "m, Df=" << data.Df << "m" << std::endl;
    std::cout << "   > Soil:    c=" << data.c << " kPa, phi=" << data.phi << " deg, gamma=" << data.gamma << " kN/m^3" << std::endl;
    std::cout << "   > Design:  FS=" << data.FS << ", Method=" << data.method << std::endl;
    std::cout << "========================================================" << std::endl;


    data.qu = calculateUltimateCapacity(data);
    data.qa = calculateAllowableCapacity(data.qu, data.FS);

    writeResults(outputFile, data);

    std::cout << "\n\n********************************************************" << std::endl;
    std::cout << "             FINAL GEOTECHNICAL RESULTS" << std::endl;
    std::cout << "********************************************************" << std::endl;
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "   Ultimate Bearing Capacity (qu): " << data.qu << " kPa" << std::endl;
    std::cout << "   Allowable Bearing Capacity (qa): " << data.qa << " kPa" << std::endl;

    std::cout << "\n--------------------------------------------------------" << std::endl;
    std::cout << "   Detailed results saved to: " << outputFile << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    std::cout << "\nPress ENTER to close this window...";
    std::cin.get();

    return 0;
}