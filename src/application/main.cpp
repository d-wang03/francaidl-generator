/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "FDModel/FDInterface.h"
#include "FDParser/FDParser.h"
#include "parser/FidlParser.h"

#include "capicxx-core-tools/CapiGenerator.h"
#include "generator/HTMLGenerator.h"
#include "someipTools/SomeipGenerator.h"
#include "utilities/list_utility.h"
#include "utilities/path_utility.h"
#include "utilities/string_utility.h"
#include <experimental/filesystem>
#include <fstream>
#include <getopt.h>
#include <sstream>
#include <unistd.h>

namespace fs = std::experimental::filesystem;

void usage(void)
{
    std::cout << "usage: francaidl-generator [[-t TYPE] [-d DIR] [-l LIC] [-s] xxx.fidl/xxx.fdepl] [-v] [-h]"
              << std::endl;
    std::cout << "francaidl-generator" << std::endl;
    std::cout << "-t TYPE, --type=TYPE\tSet code type to be generated. Values can be: doc, capi, someip, auto."
                 "When not set, the default type is auto. The type will be deducted from fdepl files."
              << std::endl;
    std::cout << "-d DIR, --dest=DIR\tSet output directory, Optional, default is current directory." << std::endl;
    std::cout << "-l LIC, --license=LIC\tSet license file, Optional, default is Apache-2.0 license header." << std::endl;
    std::cout << "-s, --stub\tGenerate stub code. It only used in capi and someip."
                 "By default, proxy code for client usage is generated."
                 "This option will generate stub code for service, additionally."
              << std::endl;
    std::cout << "-v, --version\tShow version info." << std::endl;
    std::cout << "-h, --help\tShow help info." << std::endl;
}

static struct option long_options[] = {
    {"type", optional_argument, NULL, 't'},    {"dest", optional_argument, NULL, 'd'},
    {"license", optional_argument, NULL, 'l'}, {"stub", no_argument, NULL, 's'},
    {"version", no_argument, NULL, 'v'},       {"help", no_argument, NULL, 'h'},
    {0, 0, 0, 0}};

void version(void)
{
    std::cout << "francaidl-generator, compatible to :" << std::endl;
    std::cout << "*    org.franca.core 0.12.0.1\n"
                 "*    org.genivi.commonapi.core 3.2.0\n"
                 "*    org.genivi.commonapi.someip 3.2.0.1\n"
                 "*    commit hash "
              << COMMIT_HASH << std::endl;
}

bool generateByType(const std::string &type, const fs::path &dest_dir, bool generate_stub, const std::string &license)
{
    bool ret = false;
    if (type == "doc")
    {
        std::cout << "Generating API document...";
        auto generator = std::make_shared<BstIdl::HTMLGenerator>(dest_dir.string());
        generator->setLicense(license);
        ret = generator->generate();
        std::cout << "Done!" << std::endl;
    }
    else if (type == "capi")
    {
        auto src_gen_dir = dest_dir;
        auto generator =
            std::make_shared<BstCommonAPI::CommonapiGenerator>(src_gen_dir.append("src-gen").string(), generate_stub);
        generator->setLicense(license);
        ret = generator->generate();
    }
    else if (type == "someip")
    {
        auto src_gen_dir = dest_dir;
        auto generator =
            std::make_shared<BstCommonAPI::SomeipGenerator>(src_gen_dir.append("src-gen").string(), generate_stub);
        generator->setLicense(license);
        ret = generator->generate();
    }
    else
    {
        std::cerr << "Unknown type " << type << std::endl;
    }
    return ret;
}

int main(int argc, char *argv[])
{
    CurrentAppPath::getInstance().currentAppPath(argv[0]);
    auto dest_dir = fs::current_path();
    std::string license;
    bool generate_stub = false;
    std::string type;
    int32_t opt = 0;
    int32_t option_index = 0;
    opterr = 0;
    bool use_dest_dir = false;
    while ((opt = getopt_long(argc, argv, "sd:t:l:vh", long_options, &option_index)) != -1)
    {
        switch (opt)
        {
        case 's':
            generate_stub = true;
            break;
        case 'd': {
            fs::path outpath(optarg);
            if (fs::exists(outpath) && fs::is_directory(outpath))
            {
                dest_dir = fs::canonical(std::move(outpath));
                use_dest_dir = true;
            }
            else
            {
                std::cerr << optarg << " not exists or not a directory." << std::endl;
                return 0;
            }
            break;
        }
        case 'l': {
            fs::path licFile(optarg);
            if (fs::exists(licFile) && fs::is_regular_file(licFile))
            {
                std::ifstream ifs(licFile.string());
                if (!ifs.is_open())
                {
                    std::cerr << "Failed to open " << licFile << std::endl;
                    return 0;
                }
                else
                {
                    std::stringstream ss;
                    ss << ifs.rdbuf();
                    ifs.close();
                    license = ss.str();
                }
            }
            else
            {
                std::cerr << optarg << " not exists or not a regular file." << std::endl;
                return 0;
            }
            break;
        }
        case 't':
            type = optarg;
            break;
        case 'v':
            version();
            return 0;
        case 'h':
        default:
            usage();
            return 0;
        }
    }

    if (argc != optind + 1)
    {
        usage();
        return 0;
    }

    // get full path of source .fidl/.fdepl file.
    auto fullpath = fs::path(argv[optind]);
    if (!fs::exists(fullpath))
    {
        std::cerr << fullpath << " does NOT exits!" << std::endl;
        return 0;
    }
    else if (fs::is_directory(fullpath))
    {
        std::cerr << fullpath << " is a directory!" << std::endl;
        return 0;
    }

    // calculate abspath.
    auto abspath = fs::canonical(std::move(fullpath));
    if (!use_dest_dir)
        dest_dir.append(abspath.stem().string());

    // change current path to the source file path.
    fs::current_path(abspath.parent_path());

    if (type.empty())
        type = "auto";

    // print start information.
    std::cout << "===========================================================" << std::endl;
    version();
    std::cout << "Source file        : " << abspath << std::endl;
    std::cout << "Generation type    : " << type << std::endl;
    std::cout << "Output dir         : " << dest_dir << std::endl;

    // parse file
    std::cout << "Parsing model files..." << std::endl;
    auto ext = abspath.extension().string();
    if (ext == ".fidl")
    {
        BstIdl::FidlParser parser;
        auto ret = parser.parse(abspath.filename().string());
        if (ret.empty())
        {
            std::cerr << "Parse Failed!" << std::endl;
            return 1;
        }
    }
    else if (ext == ".fdepl")
    {
        BstIdl::FDParser parser;
        auto ret = parser.parse(abspath.filename().string());
        if (ret.empty())
        {
            std::cerr << "Parse Failed!" << std::endl;
            return 2;
        }
    }
    else
    {
        std::cout << "Failed! Unsupported file." << std::endl;
        return 0;
    }
    std::cout << "Parsing Complete!" << std::endl;

    // start code generation.
    bool ret = true;
    if (type == "auto")
    {
        std::list<std::string> spec_names;
        for (const auto &fdmodel : BstIdl::FDModelManager::getInstance().getModelList())
        {
            for (const auto &spec : fdmodel->getSpecifications())
            {
                if (spec)
                    spec_names.emplace_back(spec->getName());
            }
        }
        bool generated = false;
        if (ret && contains(spec_names, "org.genivi.commonapi.core.deployment"))
        {
            std::cout << "Found Deployment Type: Common API" << std::endl;
            ret = generateByType("capi", dest_dir, generate_stub, license);
            generated = true;
        }
        if (ret && contains(spec_names, "org.genivi.commonapi.someip.deployment"))
        {
            std::cout << "Found Deployment Type: SOME/IP" << std::endl;
            ret = generateByType("someip", dest_dir, generate_stub, license);
            generated = true;
        }
        if (ret && !generated)
        {
            std::cout << "No deployment type found, generating API document..." << std::endl;
            ret = generateByType("doc", dest_dir, generate_stub, license);
        }
    }
    else
    {
        ret = generateByType(type, dest_dir, generate_stub, license);
    }

    if (ret)
        std::cout << "Code generation complete." << std::endl;
    else
        std::cerr << "Code generation failed." << std::endl;
}
