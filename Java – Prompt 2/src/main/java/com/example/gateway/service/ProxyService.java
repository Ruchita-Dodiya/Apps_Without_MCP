package com.example.gateway.service;

import com.example.gateway.config.GatewayProperties;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpEntity;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpMethod;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;
import org.springframework.web.client.RestTemplate;
import org.springframework.web.reactive.function.client.WebClient;
import reactor.core.publisher.Mono;

import java.time.Duration;
import java.util.Enumeration;

@Service
public class ProxyService {
    
    @Autowired
    private GatewayProperties gatewayProperties;
    
    private final RestTemplate restTemplate = new RestTemplate();
    private final WebClient webClient = WebClient.builder()
            .baseUrl(gatewayProperties.getBackend().getBaseUrl())
            .build();
    
    /**
     * Forward request to backend service
     * @param method - HTTP method
     * @param uri - Request URI
     * @param headers - Request headers
     * @param body - Request body
     * @return Response from backend
     */
    public ResponseEntity<String> forwardRequest(
            HttpMethod method,
            String uri,
            HttpHeaders headers,
            String body) {
        
        String url = gatewayProperties.getBackend().getBaseUrl() + uri;
        
        HttpEntity<String> entity = new HttpEntity<>(body, headers);
        
        try {
            return restTemplate.exchange(
                url,
                method,
                entity,
                String.class
            );
        } catch (Exception e) {
            throw new RuntimeException("Error forwarding request to backend: " + e.getMessage(), e);
        }
    }
    
    /**
     * Forward request using reactive WebClient (non-blocking)
     * @param method - HTTP method
     * @param uri - Request URI
     * @param headers - Request headers
     * @param body - Request body
     * @return Mono of response
     */
    public Mono<ResponseEntity<String>> forwardRequestReactive(
            HttpMethod method,
            String uri,
            HttpHeaders headers,
            String body) {
        
        return webClient
                .method(method)
                .uri(uri)
                .headers(h -> h.addAll(headers))
                .bodyValue(body != null ? body : "")
                .retrieve()
                .toEntity(String.class)
                .timeout(Duration.ofMillis(gatewayProperties.getBackend().getTimeout()));
    }
    
    /**
     * Copy headers from servlet request to Spring HttpHeaders
     * @param request - Servlet request
     * @return HttpHeaders
     */
    public HttpHeaders copyHeaders(jakarta.servlet.http.HttpServletRequest request) {
        HttpHeaders headers = new HttpHeaders();
        
        Enumeration<String> headerNames = request.getHeaderNames();
        while (headerNames.hasMoreElements()) {
            String headerName = headerNames.nextElement();
            // Skip hop-by-hop headers
            if (!isHopByHopHeader(headerName)) {
                Enumeration<String> headerValues = request.getHeaders(headerName);
                while (headerValues.hasMoreElements()) {
                    headers.add(headerName, headerValues.nextElement());
                }
            }
        }
        
        return headers;
    }
    
    /**
     * Check if header is a hop-by-hop header (should not be forwarded)
     * @param headerName - Header name
     * @return true if hop-by-hop header
     */
    private boolean isHopByHopHeader(String headerName) {
        String lowerHeader = headerName.toLowerCase();
        return lowerHeader.equals("connection") ||
               lowerHeader.equals("keep-alive") ||
               lowerHeader.equals("proxy-authenticate") ||
               lowerHeader.equals("proxy-authorization") ||
               lowerHeader.equals("te") ||
               lowerHeader.equals("trailers") ||
               lowerHeader.equals("transfer-encoding") ||
               lowerHeader.equals("upgrade");
    }
}
