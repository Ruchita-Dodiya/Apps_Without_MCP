package com.example.restapi.service;

import com.example.restapi.dto.ItemDTO;
import com.example.restapi.entity.Item;
import com.example.restapi.entity.User;
import com.example.restapi.repository.ItemRepository;
import com.example.restapi.repository.UserRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.data.domain.Page;
import org.springframework.data.domain.Pageable;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;
import java.util.stream.Collectors;

@Service
public class ItemService {
    
    @Autowired
    private ItemRepository itemRepository;
    
    @Autowired
    private UserRepository userRepository;
    
    @Transactional
    public ItemDTO createItem(ItemDTO itemDTO, String username) {
        User user = userRepository.findByUsername(username)
                .orElseThrow(() -> new RuntimeException("User not found"));
        
        Item item = new Item();
        item.setTitle(itemDTO.getTitle());
        item.setDescription(itemDTO.getDescription());
        item.setPrice(itemDTO.getPrice());
        item.setCategory(itemDTO.getCategory());
        item.setInStock(itemDTO.getInStock() != null ? itemDTO.getInStock() : true);
        item.setQuantity(itemDTO.getQuantity() != null ? itemDTO.getQuantity() : 0);
        item.setUser(user);
        
        item = itemRepository.save(item);
        return convertToDTO(item);
    }
    
    public Page<ItemDTO> getItems(String username, Pageable pageable, String search, String category, Boolean inStock) {
        User user = userRepository.findByUsername(username)
                .orElseThrow(() -> new RuntimeException("User not found"));
        
        Page<Item> items;
        
        if (search != null && !search.isEmpty()) {
            items = itemRepository.findByUserAndSearch(user, search, pageable);
        } else if (category != null && !category.isEmpty()) {
            items = itemRepository.findByUserAndCategory(user, category, pageable);
        } else if (inStock != null) {
            items = itemRepository.findByUserAndInStock(user, inStock, pageable);
        } else {
            items = itemRepository.findByUser(user, pageable);
        }
        
        return items.map(this::convertToDTO);
    }
    
    public ItemDTO getItemById(Long id, String username) {
        User user = userRepository.findByUsername(username)
                .orElseThrow(() -> new RuntimeException("User not found"));
        
        Item item = itemRepository.findByIdAndUser(id, user)
                .orElseThrow(() -> new RuntimeException("Item not found"));
        
        return convertToDTO(item);
    }
    
    @Transactional
    public ItemDTO updateItem(Long id, ItemDTO itemDTO, String username) {
        User user = userRepository.findByUsername(username)
                .orElseThrow(() -> new RuntimeException("User not found"));
        
        Item item = itemRepository.findByIdAndUser(id, user)
                .orElseThrow(() -> new RuntimeException("Item not found"));
        
        if (itemDTO.getTitle() != null) {
            item.setTitle(itemDTO.getTitle());
        }
        if (itemDTO.getDescription() != null) {
            item.setDescription(itemDTO.getDescription());
        }
        if (itemDTO.getPrice() != null) {
            item.setPrice(itemDTO.getPrice());
        }
        if (itemDTO.getCategory() != null) {
            item.setCategory(itemDTO.getCategory());
        }
        if (itemDTO.getInStock() != null) {
            item.setInStock(itemDTO.getInStock());
        }
        if (itemDTO.getQuantity() != null) {
            item.setQuantity(itemDTO.getQuantity());
        }
        
        item = itemRepository.save(item);
        return convertToDTO(item);
    }
    
    @Transactional
    public void deleteItem(Long id, String username) {
        User user = userRepository.findByUsername(username)
                .orElseThrow(() -> new RuntimeException("User not found"));
        
        Item item = itemRepository.findByIdAndUser(id, user)
                .orElseThrow(() -> new RuntimeException("Item not found"));
        
        itemRepository.delete(item);
    }
    
    private ItemDTO convertToDTO(Item item) {
        ItemDTO dto = new ItemDTO();
        dto.setId(item.getId());
        dto.setTitle(item.getTitle());
        dto.setDescription(item.getDescription());
        dto.setPrice(item.getPrice());
        dto.setCategory(item.getCategory());
        dto.setInStock(item.getInStock());
        dto.setQuantity(item.getQuantity());
        dto.setUserId(item.getUser().getId());
        dto.setCreatedAt(item.getCreatedAt());
        dto.setUpdatedAt(item.getUpdatedAt());
        return dto;
    }
}
