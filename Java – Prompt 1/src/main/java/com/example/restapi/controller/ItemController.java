package com.example.restapi.controller;

import com.example.restapi.dto.ItemDTO;
import com.example.restapi.service.ItemService;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.data.domain.Page;
import org.springframework.data.domain.PageRequest;
import org.springframework.data.domain.Pageable;
import org.springframework.data.domain.Sort;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.security.core.Authentication;
import org.springframework.web.bind.annotation.*;

@CrossOrigin(origins = "*", maxAge = 3600)
@RestController
@RequestMapping("/api/items")
public class ItemController {
    
    @Autowired
    private ItemService itemService;
    
    @PostMapping
    public ResponseEntity<ItemDTO> createItem(
            @Valid @RequestBody ItemDTO itemDTO,
            Authentication authentication) {
        String username = authentication.getName();
        ItemDTO createdItem = itemService.createItem(itemDTO, username);
        return ResponseEntity.status(HttpStatus.CREATED).body(createdItem);
    }
    
    @GetMapping
    public ResponseEntity<Page<ItemDTO>> getItems(
            @RequestParam(defaultValue = "0") int page,
            @RequestParam(defaultValue = "10") int size,
            @RequestParam(defaultValue = "createdAt") String sortBy,
            @RequestParam(defaultValue = "DESC") String sortDir,
            @RequestParam(required = false) String search,
            @RequestParam(required = false) String category,
            @RequestParam(required = false) Boolean inStock,
            Authentication authentication) {
        
        String username = authentication.getName();
        Sort sort = sortDir.equalsIgnoreCase("ASC") 
                ? Sort.by(sortBy).ascending() 
                : Sort.by(sortBy).descending();
        Pageable pageable = PageRequest.of(page, size, sort);
        
        Page<ItemDTO> items = itemService.getItems(username, pageable, search, category, inStock);
        return ResponseEntity.ok(items);
    }
    
    @GetMapping("/{id}")
    public ResponseEntity<ItemDTO> getItemById(
            @PathVariable Long id,
            Authentication authentication) {
        String username = authentication.getName();
        ItemDTO item = itemService.getItemById(id, username);
        return ResponseEntity.ok(item);
    }
    
    @PutMapping("/{id}")
    public ResponseEntity<ItemDTO> updateItem(
            @PathVariable Long id,
            @Valid @RequestBody ItemDTO itemDTO,
            Authentication authentication) {
        String username = authentication.getName();
        ItemDTO updatedItem = itemService.updateItem(id, itemDTO, username);
        return ResponseEntity.ok(updatedItem);
    }
    
    @DeleteMapping("/{id}")
    public ResponseEntity<?> deleteItem(
            @PathVariable Long id,
            Authentication authentication) {
        String username = authentication.getName();
        itemService.deleteItem(id, username);
        return ResponseEntity.ok().body(new MessageResponse("Item deleted successfully"));
    }
    
    // Message response class
    private static class MessageResponse {
        private String message;
        
        public MessageResponse(String message) {
            this.message = message;
        }
        
        public String getMessage() {
            return message;
        }
        
        public void setMessage(String message) {
            this.message = message;
        }
    }
}
