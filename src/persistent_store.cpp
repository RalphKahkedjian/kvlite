#include <kvlite/persistent_store.hpp>

#include <fstream>
#include <stdexcept>

namespace kvlite
{

  PersistentStore::PersistentStore(std::filesystem::path filePath)
    : filePath_(filePath) {
      load();
    }

  void PersistentStore::set(const std::string& key, const std::string& value)
  {
    if (key.find('\t') != std::string::npos || key.find('\n') != std::string::npos || 
        value.find('\t') != std::string::npos || value.find('\n') != std::string::npos)
      {
        throw std::invalid_argument("Key and value must not contain a tab or endline");
      }

    memoryStore_.set(key, value);
    save();
  }

  std::optional<std::string> PersistentStore::get(const std::string& key) const
  {
    return memoryStore_.get(key);
  }

  std::size_t PersistentStore::size() const
  {
    return memoryStore_.size();
  }

  bool PersistentStore::remove(const std::string& key)
  {
    bool result = memoryStore_.remove(key);
    if (result) {
      save();
    }

    return result;
  }

  void PersistentStore::load()
  {
    if (!std::filesystem::exists(filePath_)) {
      return;
    }

    std::ifstream in(filePath_);
    if (!in) {
      throw std::runtime_error("Error opening the file");
    }
    
    std::string line;
    while(std::getline(in, line)) {
      auto i = line.find('\t');
      if(i != std::string::npos) {
        
        std::string key = line.substr(0, i);
        std::string value = line.substr(i+1);
        memoryStore_.set(key, value);
      }
      else
      {
        throw std::runtime_error("File is damaged");
      }
    }
  }

  void PersistentStore::save() const
  {
    std::ofstream out(filePath_);
    if (!out) {
      throw std::runtime_error("Error opening the file");
    }

    for(const auto& pair: memoryStore_.entries()) {
      out << pair.first << '\t' << pair.second << '\n';
    }
  }

} // namespace kvlite